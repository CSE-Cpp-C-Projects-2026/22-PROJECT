
#include <iostream>
#include <string>
#include <vector>
using namespace std;
class Borrower
{
private:
    int borrowerId;
    string name;
    string address;
    string phone;
    string occupation;
public:
    Borrower()
    {
        borrowerId = 0;
        name = "";
        address = "";
        phone = "";
        occupation = "";
    }
    Borrower(int id, string n, string a,
             string p, string o)
    {
        borrowerId = id;
        name = n;
        address = a;
        phone = p;
        occupation = o;
    }
    void registerBorrower()
    {
        cout << "\nEnter Borrower ID: ";
        cin >> borrowerId;
        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, name);
        cout << "Enter Address: ";
        getline(cin, address);
        cout << "Enter Phone Number: ";
        getline(cin, phone);
        cout << "Enter Occupation: ";
        getline(cin, occupation);
        cout << "\nBorrower Registered Successfully!\n";
    }
    void displayBorrower()
    {
        cout << "\nBorrower ID : " << borrowerId;
        cout << "\nName        : " << name;
        cout << "\nAddress     : " << address;
        cout << "\nPhone       : " << phone;
        cout << "\nOccupation  : " << occupation;
    }
    int getBorrowerId()
    {
        return borrowerId;
    }
};
int main()
{
    vector<Borrower> borrowers;
    int choice;
    int searchId;
    bool found;
    do
    {
        cout << "\n================================";
        cout << "\n MICROFINANCE MANAGEMENT SYSTEM";
        cout << "\n================================";
        cout << "\n1. Register Borrower";
        cout << "\n2. Display All Borrowers";
        cout << "\n3. Search Borrower";
        cout << "\n4. Exit";
        cout << "\nEnter Your Choice: ";
        cin >> choice;
        switch(choice)
        {
            case 1:
            {
                Borrower b;
                b.registerBorrower();
                borrowers.push_back(b);
                break;
            }
            case 2:
            {
                if(borrowers.empty())
                {
                    cout << "\nNo Borrowers Found!";
                }
                else
                {
                    for(int i = 0; i < borrowers.size(); i++)
                    {
                        borrowers[i].displayBorrower();
                    }
                }
                break;
            }
            case 3:
            {
                cout << "\nEnter Borrower ID to Search: ";
                cin >> searchId;
                found = false;
                for(int i = 0; i < borrowers.size(); i++)
                {
                    if(borrowers[i].getBorrowerId() == searchId)
                    {
                        borrowers[i].displayBorrower();
                        found = true;
                        break;
                    }
                }
                if(!found)
                {
                    cout << "\nBorrower Not Found!";
                }
                break;
            }
            case 4:
                cout << "\nThank You!";
                break;
            default:
                cout << "\nInvalid Choice!";
        }
    } while(choice != 4);
    return 0;
}
