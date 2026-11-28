#include<bits/std>
using namespace std;
struct Borrower {
    int id;
    string name;
    string phone;
    bool active = true;
};
struct Loan {
    int id;
    int borrowerId;
    double principal;
    double rate;
    int tenure;
    string status = "Submitted";
    vector<double> schedule;
    vector<double> paid;
};

vector<Borrower> borrowers;
vector<Loan> loans;

int nextBorrowerId = 1;
int nextLoanId = 1;

Borrower* findBorrower(int id) {
    for (Borrower& borrower : borrowers) {
        if (borrower.id == id) return &borrower;
    }
    return nullptr;
}

Loan* findLoan(int id) {
    for (Loan& loan : loans) {
        if (loan.id == id) return &loan;
    }
    return nullptr;
}

