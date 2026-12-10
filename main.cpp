
#include <bits/stdc++.h>
using namespace std;
// 1. CUSTOM EXCEPTION CLASS
class AppException : public exception {
private:
    string message;
public:
    AppException(const string& msg) : message(msg) {}
    const char* what() const noexcept override { return message.c_str(); }
};
// 2. SMALL HELPER FUNCTIONS (input, dates, money formatting)
string readLine(const string& prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}
string readNonEmpty(const string& prompt) {
    while (true) {
        string s = readLine(prompt);
        if (!s.empty()) return s;
        cout << "  ! This field is mandatory. Please try again.\n";
    }
}
int readInt(const string& prompt) {
    while (true) {
        string s = readLine(prompt);
        try {
            size_t pos = 0;
            int v = stoi(s, &pos);
            if (pos != s.size()) throw runtime_error("junk");
            return v;
        } catch (...) {
            cout << "  ! Invalid number. Please enter a whole number.\n";
        }
    }
}
double readDouble(const string& prompt) {
    while (true) {
        string s = readLine(prompt);
        try {
            size_t pos = 0;
            double v = stod(s, &pos);
            if (pos != s.size()) throw runtime_error("junk");
            return v;
        } catch (...) {
            cout << "  ! Invalid number. Please enter a numeric value.\n";
        }
    }
}
double readDoubleDefault(const string& prompt, double def) {
    while (true) {
        string s = readLine(prompt);
        if (s.empty()) return def;
        try {
            size_t pos = 0;
            double v = stod(s, &pos);
            if (pos != s.size()) throw runtime_error("junk");
            return v;
        } catch (...) {
            cout << "  ! Invalid number.\n";
        }
    }
}
string money(double v) {
    ostringstream oss;
    oss << fixed << setprecision(2) << v;
    return oss.str();
}
void printLine() { cout << string(100, '-') << "\n"; }
/* ---------- DATE HELPERS (dates are stored  dd-mm-yyyy) ---------- */
bool isLeap(int y) { return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0); }
int daysInMonth(int m, int y) {
    int d[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (m == 2 && isLeap(y)) return 29;
    return d[m - 1];
}
bool validDate(const string& s) {
    if (s.size() != 10 || s[2] != '-' || s[5] != '-') return false;
    int d, m, y;
    try {
        d = stoi(s.substr(0, 2));
        m = stoi(s.substr(3, 2));
        y = stoi(s.substr(6, 4));
    } catch (...) { return false; }
    if (y < 2000 || y > 2100) return false;
    if (m < 1 || m > 12) return false;
    if (d < 1 || d > daysInMonth(m, y)) return false;
    return true;
}
string readDate(const string& prompt) {
    while (true) {
        string s = readLine(prompt);
        if (validDate(s)) return s;
        cout << "  ! Invalid date. Use format dd-mm-yyyy (e.g. 15-08-2024).\n";
    }
}
int dateKey(const string& s) {
    int d = stoi(s.substr(0, 2));
    int m = stoi(s.substr(3, 2));
    int y = stoi(s.substr(6, 4));
    return y * 10000 + m * 100 + d;
}
string today() {
    time_t t = time(0);
    tm* now = localtime(&t);
    char buf[11];
    strftime(buf, 11, "%d-%m-%Y", now);
    return string(buf);
}
string addMonths(const string& s, int months) {
    int d = stoi(s.substr(0, 2));
    int m = stoi(s.substr(3, 2));
    int y = stoi(s.substr(6, 4));
    m += months;
    y += (m - 1) / 12;
    m = (m - 1) % 12 + 1;
    if (d > daysInMonth(m, y)) d = daysInMonth(m, y);
    char buf[32];
    snprintf(buf, sizeof(buf), "%02d-%02d-%04d", d, m, y);
    return string(buf);
}
/* split a text line by a delimiter (used for text file reading) */
vector<string> split(const string& s, char delim) {
    vector<string> parts;
    string cur;
    for (char c : s) {
        if (c == delim) { parts.push_back(cur); cur.clear(); }
        else cur += c;
    }
    parts.push_back(cur);
    return parts;
}
// 3. TEMPLATES  (function template + class template + specialization)
template <typename T>
class Accumulator {
private:
    T total;
public:
    Accumulator() : total(T()) {}
    void add(const T& value) { total = total + value; }
    T value() const { return total; }
};
template <>
class Accumulator<string> {
private:
    string total;
public:
    Accumulator() : total("") {}
    void add(const string& value) {
        if (!total.empty()) total += ", ";
        total += value;
    }
    string value() const { return total; }
};
template <typename T>
T maxOf(const vector<T>& items) {
    if (items.empty()) throw AppException("maxOf: the list is empty");
    T best = items[0];
    for (size_t i = 1; i < items.size(); i++)
        if (items[i] > best) best = items[i];
    return best;
}
// 4. RECURSION  (used to total up instalments)
struct Instalment {
    int    number;
    string dueDate;
    double openingBalance, principalPart, interestPart, dueAmount, paidAmount, closingBalance;
    Instalment()
        : number(0), openingBalance(0), principalPart(0), interestPart(0),
          dueAmount(0), paidAmount(0), closingBalance(0) {}
};
double sumDueFrom(const vector<Instalment>& list, int index) {
    if (index >= (int)list.size()) return 0.0;          // base case
    return list[index].dueAmount + sumDueFrom(list, index + 1);  // recursive call
}
// 5. BINARY FILE MIRROR STRUCTS (fixed size, safe for read/write)
struct InstalmentBin {
    int    number;
    char   dueDate[12];
    double openingBalance, principalPart, interestPart, dueAmount, paidAmount, closingBalance;
};
struct LoanBin {
    int loanId, appId, borrowerId;
    double principal, rate, totalPayable, paidAmount;
    int    tenure;
    char method[16], startDate[12], status[16];
    int    scheduleCount;
};
// 6. OOP : ABSTRACT BASE CLASS  ->  DERIVED CLASS
class Person {
protected:
    int    id;
    string name, contact;
public:
    Person() : id(0), name(""), contact("") {}
    Person(int id, const string& n, const string& c) : id(id), name(n), contact(c) {}
    Person(const Person&) = default; // copy ctor
    virtual ~Person() {}                       // virtual destructor
    virtual void display() const = 0;          // pure virtual -> abstract class
    virtual string role() const { return "Person"; }
    int    getId()      const { return id; }
    string getName()    const { return name; }
    string getContact() const { return contact; }
    void setName(const string& n)    { name = n; }
    void setContact(const string& c) { contact = c; }
};
class Borrower : public Person {
private:
    string address, occupation, groupName, status;          // Active / Inactive / Blacklisted
public:
    static int nextId;      // static member
    Borrower() : Person(), address(""), occupation(""), groupName(""), status("Active") {}
    Borrower(int id, string n, string c, string a, string o, string g)
        : Person(id, n, c), address(a), occupation(o), groupName(g), status("Active") {}
    void display() const override {
        cout << left << setw(5)  << id << setw(20) << name.substr(0, 19)
             << setw(14) << contact.substr(0, 13) << setw(20) << address.substr(0, 19)
             << setw(14) << occupation.substr(0, 13)
             << setw(12) << groupName.substr(0, 11) << setw(10) << status << "\n";
    }
    string role() const override { return "Borrower"; }
    bool operator==(const Borrower& other) const { return id == other.id; }
    string getAddress()    const { return address; }
    string getOccupation() const { return occupation; }
    string getGroupName()  const { return groupName; }
    string getStatus()     const { return status; }
    void setAddress(const string& a)    { address = a; }
    void setOccupation(const string& o) { occupation = o; }
    void setGroupName(const string& g)  { groupName = g; }
    void setStatus(const string& s)     { status = s; }
};
int Borrower::nextId = 1;
// 7. LOAN APPLICATION CLASS
class LoanApplication {
private:
    int appId, borrowerId;
    double principal;
    string purpose;
    int    tenure;
    double rate;
    string method;          // FLAT or REDUCING
    string date, status;// Submitted / Under Review / Approved / Rejected / Disbursed
    string remarks;
    double approvedAmount;
public:
    static int nextId;
    LoanApplication()
        : appId(0), borrowerId(0), principal(0), tenure(0), rate(0),
          method("FLAT"), date(""), status("Submitted"), remarks(""), approvedAmount(0) {}
    LoanApplication(int aid, int bid, double p, string pur, int t, double r, string m, string d)
        : appId(aid), borrowerId(bid), principal(p), purpose(pur), tenure(t), rate(r),
          method(m), date(d), status("Submitted"), remarks(""), approvedAmount(0) {}
    int    getAppId()       const { return appId; }
    int    getBorrowerId()  const { return borrowerId; }
    double getPrincipal()   const { return principal; }
    string getPurpose()     const { return purpose; }
    int    getTenure()      const { return tenure; }
    double getRate()        const { return rate; }
    string getMethod()      const { return method; }
    string getDate()        const { return date; }
    string getStatus()      const { return status; }
    string getRemarks()     const { return remarks; }
    double getApprovedAmount() const { return approvedAmount; }
    void setStatus(const string& s)   { status = s; }
    void setRemarks(const string& r)  { remarks = r; }
    void setApprovedAmount(double a)  { approvedAmount = a; }
    void display() const {
        cout << "  App ID       : " << appId << "\n";
        cout << "  Borrower ID  : " << borrowerId << "\n";
        cout << "  Principal    : " << money(principal) << "\n";
        cout << "  Purpose      : " << purpose << "\n";
        cout << "  Tenure       : " << tenure << " months\n";
        cout << "  Interest     : " << rate << " % p.a. (" << method << ")\n";
        cout << "  Applied On   : " << date << "\n";
        cout << "  Status       : " << status << "\n";
        cout << "  Approved Amt : " << money(approvedAmount) << "\n";
        cout << "  Remarks      : " << remarks << "\n";
    }
};
int LoanApplication::nextId = 1;
bool validTransition(const string& from, const string& to) {
    if (from == "Submitted"    && to == "Under Review") return true;
    if (from == "Under Review" && (to == "Approved" || to == "Rejected")) return true;
    if (from == "Approved"     && to == "Disbursed")    return true;
    return false;
}
// 8. INTEREST CALCULATION VIA FUNCTION POINTERS
typedef double (*CalcFunc)(double principal, double rate, int months);
double flatTotalPayable(double p, double rate, int n) { return p + (p * rate * n) / 1200.0; }
double reducingTotalPayable(double p, double rate, int n) {
    double r = rate / 1200.0;
    if (r == 0.0) return p;
    double factor = 1.0;
    for (int i = 0; i < n; i++) factor *= (1.0 + r);
    double emi = p * r * factor / (factor - 1.0);
    return emi * n;
}
CalcFunc chooseCalc(const string& method) {
    if (method == "REDUCING") return reducingTotalPayable;
    return flatTotalPayable;
}
// 9. LOAN CLASS  (with operator overloading & friend function)
class Loan {
private:
    int loanId, appId, borrowerId;
    double principal, rate;
    int    tenure;
    string method, startDate;
    double totalPayable, paidAmount;
    string status;                 // Active / Closed
    vector<Instalment> schedule;
public:
    static int nextId;
    Loan()
        : loanId(0), appId(0), borrowerId(0), principal(0), rate(0), tenure(0),
          method("FLAT"), startDate(""), totalPayable(0), paidAmount(0), status("Active") {}
    Loan(int lid, int aid, int bid, double p, double r, int t, string m, string sd)
        : loanId(lid), appId(aid), borrowerId(bid), principal(p), rate(r), tenure(t),
          method(m), startDate(sd), totalPayable(0), paidAmount(0), status("Active") {}
    int    getLoanId()     const { return loanId; }
    int    getAppId()      const { return appId; }
    int    getBorrowerId() const { return borrowerId; }
    double getPrincipal()  const { return principal; }
    double getRate()       const { return rate; }
    int    getTenure()     const { return tenure; }
    string getMethod()     const { return method; }
    string getStartDate()  const { return startDate; }
    double getTotalPayable() const { return totalPayable; }
    double getPaidAmount()   const { return paidAmount; }
    string getStatus()       const { return status; }
    const vector<Instalment>& getSchedule() const { return schedule; }
    void setSchedule(const vector<Instalment>& s) { schedule = s; }
    void setTotalPayable(double t) { totalPayable = t; }
    void setPaidAmount(double p)   { paidAmount = p; }
    void setStatus(const string& s) { status = s; }
    double outstanding() const { return totalPayable - paidAmount; }
    void generateSchedule() {
        schedule.clear();
        CalcFunc calc = chooseCalc(method);          // function pointer call
        double total = calc(principal, rate, tenure);
        double opening = principal;
        if (method == "FLAT") {
            double perPrincipal = principal / tenure;
            double perInterest  = (total - principal) / tenure;
            for (int i = 1; i <= tenure; i++) {
                Instalment ins;
                ins.number         = i;
                ins.dueDate        = addMonths(startDate, i);
                ins.openingBalance = opening;
                ins.interestPart   = perInterest;
                ins.principalPart  = (i == tenure) ? opening : perPrincipal;
                ins.dueAmount      = ins.principalPart + ins.interestPart;
                ins.paidAmount     = 0;
                ins.closingBalance = opening - ins.principalPart;
                opening = ins.closingBalance;
                schedule.push_back(ins);
            }
        } else { // REDUCING BALANCE
            double emi = total / tenure;
            double monthlyRate = rate / 1200.0;
            for (int i = 1; i <= tenure; i++) {
                Instalment ins;
                ins.number         = i;
                ins.dueDate        = addMonths(startDate, i);
                ins.openingBalance = opening;
                ins.interestPart   = opening * monthlyRate;
                if (i == tenure) {
                    ins.principalPart = opening;
                    ins.dueAmount     = ins.principalPart + ins.interestPart;
                } else {
                    ins.principalPart = emi - ins.interestPart;
                    ins.dueAmount     = emi;
                }
                ins.paidAmount     = 0;
                ins.closingBalance = opening - ins.principalPart;
                if (ins.closingBalance < 0.005) ins.closingBalance = 0;
                opening = ins.closingBalance;
                schedule.push_back(ins);
            }
        }
        totalPayable = sumDueFrom(schedule, 0);   // RECURSION used here
        paidAmount   = 0;
        status       = "Active";
    }
    double applyPayment(double amount) {
        if (amount <= 0)
            throw AppException("Payment amount must be positive.");
        double maxAllowed = totalPayable - paidAmount;
        if (amount > maxAllowed + 0.005)
            throw AppException("Payment exceeds the outstanding balance of " + money(maxAllowed) + ".");
        double remaining = amount;
        for (size_t i = 0; i < schedule.size() && remaining > 0.0001; i++) {
            double gap = schedule[i].dueAmount - schedule[i].paidAmount;
            if (gap > 0.0001) {
                double pay = (gap < remaining) ? gap : remaining;
                schedule[i].paidAmount += pay;
                remaining -= pay;
            }
        }
        double applied = amount - remaining;
        paidAmount += applied;
        if (totalPayable - paidAmount <= 0.01) {   // fully repaid
            paidAmount = totalPayable;
            status = "Closed";
        }
        return applied;
    }
    void reversePayment(double amount) {
        double remaining = amount;
        for (int i = (int)schedule.size() - 1; i >= 0 && remaining > 0.0001; i--) {
            double back = min(schedule[i].paidAmount, remaining);
            schedule[i].paidAmount -= back;
            remaining -= back;
        }
        paidAmount -= amount;
        if (paidAmount < 0) paidAmount = 0;
        if (status == "Closed" && outstanding() > 0.01) status = "Active";
    }
    Loan& operator+=(double amount) {
        applyPayment(amount);
        return *this;
    }
    friend double netOutstanding(const Loan& L);
    LoanBin toBin() const {
        LoanBin b;
        b.loanId        = loanId;
        b.appId         = appId;
        b.borrowerId    = borrowerId;
        b.principal     = principal;
        b.rate          = rate;
        b.totalPayable  = totalPayable;
        b.paidAmount    = paidAmount;
        b.tenure        = tenure;
        strncpy(b.method, method.c_str(), 15);       b.method[15] = '\0';
        strncpy(b.startDate, startDate.c_str(), 11); b.startDate[11] = '\0';
        strncpy(b.status, status.c_str(), 15);       b.status[15] = '\0';
        b.scheduleCount = (int)schedule.size();
        return b;
    }
    static Loan fromBin(const LoanBin& b) {
        Loan L;
        L.loanId       = b.loanId;
        L.appId        = b.appId;
        L.borrowerId   = b.borrowerId;
        L.principal    = b.principal;
        L.rate         = b.rate;
        L.totalPayable = b.totalPayable;
        L.paidAmount   = b.paidAmount;
        L.tenure       = b.tenure;
        L.method       = b.method;
        L.startDate    = b.startDate;
        L.status       = b.status;
        return L;
    }
};
int Loan::nextId = 1;
double netOutstanding(const Loan& L) {
    if (L.status == "Closed") return 0.0;
    return L.totalPayable - L.paidAmount;
}
// 10. PAYMENT / RECEIPT STRUCT
struct Payment {
    int receiptNo, loanId;
    string date;
    double amount;
    string mode;
    Payment() : receiptNo(0), loanId(0), amount(0) {}
};
// 11. GLOBAL DATA (simulation database)
struct Config {
    double maxLoanAmount;
    int    maxActiveLoans;
    double defaultRate;
    string defaultMethod;
    Config() : maxLoanAmount(200000.0), maxActiveLoans(2), defaultRate(12.0), defaultMethod("FLAT") {}
};
Config config;
vector<Borrower>        borrowers;
vector<LoanApplication> applications;
vector<Loan>            loans;
vector<Payment>         payments;
stack<int> undoStack;      // receipt numbers for undo
queue<int> pendingQueue;   // FIFO of application IDs awaiting review
int nextReceiptNo = 1;
// 12. LOOKUP HELPERS (use STL find_if / count_if)
int findBorrowerIndex(int id) {
    auto it = find_if(borrowers.begin(), borrowers.end(), [id](const Borrower& b) { return b.getId() == id; });
    if (it == borrowers.end()) return -1;
    return (int)(it - borrowers.begin());
}
int findApplicationIndex(int id) {
    auto it = find_if(applications.begin(), applications.end(),
                      [id](const LoanApplication& a) { return a.getAppId() == id; });
    if (it == applications.end()) return -1;
    return (int)(it - applications.begin());
}
int findLoanIndex(int id) {
    auto it = find_if(loans.begin(), loans.end(), [id](const Loan& l) { return l.getLoanId() == id; });
    if (it == loans.end()) return -1;
    return (int)(it - loans.begin());
}
int countActiveLoans(int borrowerId) {
    return (int)count_if(loans.begin(), loans.end(), [borrowerId](const Loan& L) {
            return L.getBorrowerId() == borrowerId && L.getStatus() != "Closed";
        });
}
// 13. BORROWER FEATURES
void registerBorrower() {
    cout << "\n--- Register Borrower ---\n";
    int id = readInt("Borrower ID (0 = auto-generate): ");
    if (id == 0) id = Borrower::nextId;
    for (const Borrower& b : borrowers)
        if (b.getId() == id)
            throw AppException("Borrower ID " + to_string(id) + " already exists.");
    string name    = readNonEmpty("Name       : ");
    string contact = readNonEmpty("Contact    : ");
    string addr    = readNonEmpty("Address    : ");
    string occ     = readNonEmpty("Occupation : ");
    string grp     = readLine   ("Group (optional): ");
    Borrower b(id, name, contact, addr, occ, grp);
    borrowers.push_back(b);
    if (id >= Borrower::nextId) Borrower::nextId = id + 1;
    cout << "  Borrower registered successfully with ID " << id << ".\n";
}
void searchBorrowerById() {
    int id = readInt("Borrower ID to search: ");
    int i = findBorrowerIndex(id);
    if (i == -1) throw AppException("No borrower found with ID " + to_string(id) + "."); // TC06
    cout << "\n  ID         : " << borrowers[i].getId() << "\n";
    cout << "  Name       : " << borrowers[i].getName() << "\n";
    cout << "  Contact    : " << borrowers[i].getContact() << "\n";
    cout << "  Address    : " << borrowers[i].getAddress() << "\n";
    cout << "  Occupation : " << borrowers[i].getOccupation() << "\n";
    cout << "  Group      : " << borrowers[i].getGroupName() << "\n";
    cout << "  Status     : " << borrowers[i].getStatus() << "\n";
}
void searchBorrowerByName() {
    string key = readNonEmpty("Enter name / part of name: ");
    string lower = key;
    for (char& c : lower) c = tolower(c);
    int found = 0;
    for (const Borrower& b : borrowers) {
        string n = b.getName();
        for (char& c : n) c = tolower(c);
        if (n.find(lower) != string::npos) {
            cout << "  " << b.getId() << " - " << b.getName() << " (" << b.getStatus() << ")\n";
            found++;
        }
    }
    if (found == 0) cout << "  No matching borrower found.\n";
}
void updateBorrower() {
    int id = readInt("Borrower ID to update: ");
    int i = findBorrowerIndex(id);
    if (i == -1) throw AppException("Borrower not found.");
    cout << "Press Enter to keep the existing value.\n";
    string s;
    s = readLine("Name [" + borrowers[i].getName() + "]: ");
    if (!s.empty()) borrowers[i].setName(s);
    s = readLine("Contact [" + borrowers[i].getContact() + "]: ");
    if (!s.empty()) borrowers[i].setContact(s);
    s = readLine("Address [" + borrowers[i].getAddress() + "]: ");
    if (!s.empty()) borrowers[i].setAddress(s);
    s = readLine("Occupation [" + borrowers[i].getOccupation() + "]: ");
    if (!s.empty()) borrowers[i].setOccupation(s);
    s = readLine("Group [" + borrowers[i].getGroupName() + "]: ");
    if (!s.empty()) borrowers[i].setGroupName(s);
    cout << "  Borrower updated.\n";
}
void changeBorrowerStatus() {
    int id = readInt("Borrower ID: ");
    int i = findBorrowerIndex(id);
    if (i == -1) throw AppException("Borrower not found.");
    cout << "Current status: " << borrowers[i].getStatus() << "\n";
    cout << "1. Active   2. Inactive   3. Blacklisted\n";
    int ch = readInt("Choose new status: ");
    if (ch == 1)      borrowers[i].setStatus("Active");
    else if (ch == 2) borrowers[i].setStatus("Inactive");
    else if (ch == 3) borrowers[i].setStatus("Blacklisted");
    else throw AppException("Invalid status choice.");
    cout << "  Status updated to " << borrowers[i].getStatus() << ".\n";
}
bool compareBorrowerByName(const Borrower& a, const Borrower& b) { return a.getName() < b.getName(); }
void listBorrowers() {
    if (borrowers.empty()) { cout << "  No borrowers registered.\n"; return; }
    vector<Borrower> copy = borrowers;
    sort(copy.begin(), copy.end(), compareBorrowerByName);   // STL sort
    int n = (int)copy.size();
    Person** list = new Person*[n];          // dynamic array of base pointers
    for (int i = 0; i < n; i++)
        list[i] = new Borrower(copy[i]);     // copy constructor used here
    cout << "\n";
    cout << left << setw(5) << "ID" << setw(20) << "Name" << setw(14) << "Contact"
         << setw(20) << "Address" << setw(14) << "Occupation"
         << setw(12) << "Group" << setw(10) << "Status" << "\n";
    printLine();
    for (int i = 0; i < n; i++)
        list[i]->display();                  // virtual call (runtime polymorphism)
    for (int i = 0; i < n; i++) delete list[i];   // free each object
    delete[] list;                                 // free the array
}
struct MenuItem {
    const char* label;
    void (*action)();
};
void runMenu(const string& title, const vector<MenuItem>& items, const char* back = "Back") {
    while (true) {
        cout << "\n=== " << title << " ===\n";
        for (size_t i = 0; i < items.size(); ++i)
            cout << i + 1 << ". " << items[i].label << "\n";
        cout << "0. " << back << "\n";
        int choice = readInt("Choice: ");
        if (choice == 0) return;
        if (choice < 1 || static_cast<size_t>(choice) > items.size()) {
            cout << "  ! Invalid menu option.\n";
            continue;
        }
        try {
            items[choice - 1].action();
        } catch (const AppException& e) {
            cout << "\n  !! " << e.what() << "\n";
        } catch (const exception& e) {
            cout << "\n  !! Unexpected error: " << e.what() << "\n";
        }
    }
}
void borrowerMenu() {
    runMenu("BORROWER MANAGEMENT", {
        {"Register Borrower", registerBorrower},
        {"Search by ID", searchBorrowerById},
        {"Search by Name", searchBorrowerByName},
        {"Update Borrower", updateBorrower},
        {"Change Status", changeBorrowerStatus},
        {"List All (sorted by name)", listBorrowers}
    });
}
// 14. LOAN APPLICATION FEATURES
void newApplication() {
    cout << "\n--- New Loan Application ---\n";
    int bid = readInt("Borrower ID: ");
    int bi = findBorrowerIndex(bid);
    if (bi == -1) throw AppException("Related-record check failed: no borrower with that ID."); // TC04
    if (borrowers[bi].getStatus() != "Active")
        throw AppException("Borrower is not Active (current status: " + borrowers[bi].getStatus() + ").");
    if (countActiveLoans(bid) >= config.maxActiveLoans)
        throw AppException("Borrower already has the maximum allowed active loans (" +
                           to_string(config.maxActiveLoans) + ").");
    double principal = readDouble("Requested principal: ");
    if (principal <= 0)
        throw AppException("Principal must be greater than zero.");
    if (principal > config.maxLoanAmount)
        throw AppException("Requested amount exceeds the maximum limit of " + money(config.maxLoanAmount) + "."); // TC12
    string purpose = readNonEmpty("Purpose: ");
    int tenure = readInt("Tenure in months (1-60): ");
    if (tenure < 1 || tenure > 60)
        throw AppException("Tenure must be between 1 and 60 months.");
    double rate = readDoubleDefault("Interest rate % p.a. [" + money(config.defaultRate) + "]: ",
                                    config.defaultRate);
    if (rate < 0 || rate > 50)
        throw AppException("Interest rate must be between 0 and 50.");
    string ms = readLine("Interest method (FLAT/REDUCING) [" + config.defaultMethod + "]: ");
    string method = ms.empty() ? config.defaultMethod : ms;
    for (char& c : method) c = toupper(c);
    if (method != "FLAT" && method != "REDUCING")
        throw AppException("Interest method must be FLAT or REDUCING.");
    string date = readDate("Application date (dd-mm-yyyy): ");
    LoanApplication a(LoanApplication::nextId, bid, principal, purpose, tenure, rate, method, date);
    applications.push_back(a);
    pendingQueue.push(a.getAppId());          // FIFO queue of pending applications
    LoanApplication::nextId++;
    cout << "  Application submitted with ID " << a.getAppId() << " (status: Submitted).\n";
}
void showAllApplications() {
    if (applications.empty()) { cout << "  No applications recorded.\n"; return; }
    cout << "\n";
    cout << left << setw(6) << "AppID" << setw(8) << "BorID" << right << setw(12) << "Principal"
         << setw(8) << "Tenure" << setw(8) << "Rate" << setw(12) << "Method"
         << "  " << left << setw(14) << "Status" << "Date\n";
    printLine();
    for (const LoanApplication& a : applications) {
        cout << left << setw(6) << a.getAppId() << setw(8) << a.getBorrowerId()
             << right << setw(12) << money(a.getPrincipal())
             << setw(8) << a.getTenure() << setw(8) << a.getRate() << setw(12) << a.getMethod() << "  "
             << left << setw(14) << a.getStatus() << a.getDate() << "\n";
    }
}
void processPendingQueue() {
    if (pendingQueue.empty()) { cout << "  Pending queue is empty.\n"; return; }
    int appId = pendingQueue.front();
    int ai = findApplicationIndex(appId);
    if (ai == -1) { pendingQueue.pop(); cout << "  (stale queue entry removed)\n"; return; }
    LoanApplication& a = applications[ai];
    cout << "\nNext application in the FIFO queue:\n";
    a.display();
    cout << "\n1. Mark Under Review\n";
    cout << "2. Approve\n";
    cout << "3. Reject\n";
    cout << "0. Leave in queue\n";
    int ch = readInt("Choice: ");
    if (ch == 0) return;
    if (ch == 1) {
        if (!validTransition(a.getStatus(), "Under Review"))
            throw AppException("Invalid workflow transition: " + a.getStatus() + " -> Under Review.");
        a.setStatus("Under Review");
        cout << "  Application marked Under Review.\n";
        return;
    }
    if (ch == 2) {
        if (!validTransition(a.getStatus(), "Approved"))
            throw AppException("Invalid workflow transition: " + a.getStatus() + " -> Approved.");
        double amt = readDoubleDefault("Approved amount [" + money(a.getPrincipal()) + "]: ", a.getPrincipal());
        if (amt <= 0) throw AppException("Approved amount must be positive.");
        if (amt > a.getPrincipal())
            throw AppException("Approved amount cannot exceed the requested amount.");
        if (amt > config.maxLoanAmount)
            throw AppException("Approved amount exceeds the maximum loan limit.");
        string remarks = readLine("Review remarks: ");
        a.setApprovedAmount(amt);
        a.setRemarks(remarks);
        a.setStatus("Approved");
        pendingQueue.pop();
        cout << "  Application approved.\n";
        return;
    }
    if (ch == 3) {
        if (!validTransition(a.getStatus(), "Rejected"))
            throw AppException("Invalid workflow transition: " + a.getStatus() + " -> Rejected.");
        string remarks = readLine("Rejection remarks: ");
        a.setRemarks(remarks);
        a.setStatus("Rejected");
        pendingQueue.pop();
        cout << "  Application rejected.\n";
        return;
    }
    cout << "  ! Invalid option.\n";
}
void showSchedule(const Loan& L) {
    cout << "\nLoan #" << L.getLoanId() << "  Borrower #" << L.getBorrowerId()
         << "  Principal " << money(L.getPrincipal()) << "  Rate " << L.getRate() << "%"
         << "  Tenure " << L.getTenure() << "m" << "  Method " << L.getMethod()
         << "  Status " << L.getStatus() << "\n";
    printLine();
    cout << left << setw(4) << "No" << setw(12) << "Due Date"
         << right << setw(12) << "Opening" << setw(11) << "Principal"
         << setw(11) << "Interest" << setw(11) << "Due"
         << setw(11) << "Paid" << setw(12) << "Closing" << "\n";
    printLine();
    for (const Instalment& ins : L.getSchedule()) {
        cout << left << setw(4) << ins.number << setw(12) << ins.dueDate
             << right << fixed << setprecision(2) << setw(12) << ins.openingBalance
             << setw(11) << ins.principalPart << setw(11) << ins.interestPart
             << setw(11) << ins.dueAmount << setw(11) << ins.paidAmount
             << setw(12) << ins.closingBalance << "\n";
    }
    printLine();
    cout << "Total payable: " << money(L.getTotalPayable()) << "   Paid: " << money(L.getPaidAmount())
         << "   Outstanding: " << money(L.outstanding()) << "\n";
}
void disburseApplication() {
    int appId = readInt("Application ID to disburse: ");
    int ai = findApplicationIndex(appId);
    if (ai == -1) throw AppException("Application not found.");
    LoanApplication& a = applications[ai];
    if (a.getStatus() != "Approved")
        throw AppException("Only an Approved application can be disbursed (current: " +
                           a.getStatus() + ").");
    if (countActiveLoans(a.getBorrowerId()) >= config.maxActiveLoans)
        throw AppException("Borrower already has the maximum number of active loans.");
    double amt = (a.getApprovedAmount() > 0) ? a.getApprovedAmount() : a.getPrincipal();
    if (amt > config.maxLoanAmount)
        throw AppException("Approved amount exceeds the configured maximum.");
    string startDate = readDate("Disbursement date (dd-mm-yyyy): ");
    Loan L(Loan::nextId, a.getAppId(), a.getBorrowerId(),
           amt, a.getRate(), a.getTenure(), a.getMethod(), startDate);
    L.generateSchedule();
    loans.push_back(L);
    Loan::nextId++;
    a.setStatus("Disbursed");
    cout << "  Loan #" << L.getLoanId() << " disbursed successfully.\n";
    showSchedule(loans.back());
}
void applicationMenu() {
    runMenu("LOAN APPLICATIONS", {
        {"New Application", newApplication},
        {"Review Next Pending (FIFO queue)", processPendingQueue},
        {"Disburse Approved Application", disburseApplication},
        {"View All Applications", showAllApplications}
    });
}
// 15. REPAYMENT FEATURES
void viewSchedule() {
    int lid = readInt("Loan ID: ");
    int li = findLoanIndex(lid);
    if (li == -1) throw AppException("Loan not found.");
    showSchedule(loans[li]);
}
void recordPayment() {
    int lid = readInt("Loan ID: ");
    int li = findLoanIndex(lid);
    if (li == -1) throw AppException("Loan not found.");
    Loan& L = loans[li];
    if (L.getStatus() == "Closed") throw AppException("This loan is already fully repaid.");
    showSchedule(L);
    double amt = readDouble("Payment amount: ");
    string date = readDate("Payment date (dd-mm-yyyy): ");
    string mode = readNonEmpty("Mode (Cash / UPI / Bank): ");
    L += amt;      // OPERATOR OVERLOADING in action (may throw)
    Payment p;
    p.receiptNo = nextReceiptNo++;
    p.loanId    = lid;
    p.date      = date;
    p.amount    = amt;
    p.mode      = mode;
    payments.push_back(p);
    undoStack.push(p.receiptNo);   // STACK used for undo
    cout << "  Payment recorded. Receipt No: " << p.receiptNo << "\n";
    cout << "  Loan outstanding now: " << money(L.outstanding()) << "\n";
}
void undoLastPayment() {
    if (undoStack.empty())
        throw AppException("There is no payment recorded in this session to undo.");
    int rno = undoStack.top();
    int idx = -1;
    for (int i = 0; i < (int)payments.size(); i++)
        if (payments[i].receiptNo == rno) { idx = i; break; }
    if (idx == -1) throw AppException("Payment record not found.");
    Payment p = payments[idx];
    int li = findLoanIndex(p.loanId);
    if (li == -1) throw AppException("Associated loan not found.");
    loans[li].reversePayment(p.amount);
    payments.erase(payments.begin() + idx);
    undoStack.pop();
    cout << "  Payment (receipt " << rno << ") reversed successfully.\n";
    cout << "  Loan outstanding now: " << money(loans[li].outstanding()) << "\n";
}
void viewOverdue() {
    string t = today();
    int tk = dateKey(t);
    Accumulator<int>    countAcc;
    Accumulator<double> amountAcc;
    cout << "\nOverdue instalments as on " << t << "\n";
    printLine();
    for (const Loan& L : loans) {
        for (const Instalment& ins : L.getSchedule()) {
            double gap = ins.dueAmount - ins.paidAmount;
            if (gap > 0.01 && dateKey(ins.dueDate) < tk) {
                cout << "Loan #" << L.getLoanId() << "  Borrower #" << L.getBorrowerId()
                     << "  Instalment " << ins.number << "  Due " << ins.dueDate
                     << "  Pending " << money(gap) << "\n";
                countAcc.add(1);
                amountAcc.add(gap);
            }
        }
    }
    printLine();
    if (countAcc.value() == 0)
        cout << "  No overdue instalments. Well done!\n";
    else
        cout << "  Total overdue: " << countAcc.value()
             << " instalment(s), amount " << money(amountAcc.value()) << "\n";
}
void repaymentMenu() {
    runMenu("REPAYMENT", {
        {"View Repayment Schedule", viewSchedule},
        {"Record Payment", recordPayment},
        {"Undo Last Payment", undoLastPayment},
        {"View Overdue Instalments", viewOverdue}
    });
}
int main() {
    runMenu("MICROFINANCE LOAN MANAGEMENT", {
        {"Borrower Management", borrowerMenu},
        {"Loan Applications", applicationMenu},
        {"Repayment", repaymentMenu}
    }, "Exit");
}
