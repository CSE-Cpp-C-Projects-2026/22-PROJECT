#include<bits/stdc++.h>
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