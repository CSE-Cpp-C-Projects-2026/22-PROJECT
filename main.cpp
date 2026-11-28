#include<bits/stdc++.h>
using namespace std;
class borrower{
private:
int id;
string name;
string address;
string phone;
string occupation;
bool active = true;
public:
borrower(){
cout<<"Enter the name of the user:";
getline(cin,name);
cout<<"Enter your ID:";
cin>>id;
cin.ignore();
cout<<"Enter your address:";
getline(cin,address);
cout<<"Enter your contact number:";
cin>>phone;
cout<<"Enter your occupation:"; /* i used getline because if i add a occupation with space it will not take 
the full occupation name so i used getline to take the full occupation name.
*/
getline(cin,occupation);
}
void displaydetails(){
cout<<"Name of the borrower is "<<name<<endl;
cout<<"ID of the borrower is "<<id<<endl;
cout<<"Address of the borrower is "<<address<<endl;
cout<<"Contact number of the borrower is "<<phone<<endl;
cout<<"Occupation of the borrower is "<<occupation<<endl;
cout<<"Status of the borrower is "<<(active?"Active":"Inactive")<<endl;
}
int getID(){          //we use the getfunctions because the data members are private and we cannot access them directly from outside the class
return id;            //so get functions are used to access the private data members of the class
}
string getName(){
return name;
}   
string getAddress(){
return address;
}
string getPhone(){
return phone;
}
string getoccupation(){
    return occupation;
}
string getStatus(){
    return (active?"Active":"Inactive");
}
void updateDetails(){
cout<<"Enter the name of the user:";
getline(cin,name);  
cout<<"Enter your address:";  
getline(cin,address);
cout<<"Enter your contact number:";  
cin>>phone;
cin.ignore(); 
cout<<"Enter your occupation:";   
getline(cin,occupation);
}
};
int main(){
    borrower b1;
    cout<<"\n---------display details-------\n";
    b1.displaydetails();    
    cout<<"\n--------updatedetails------\n";
    b1.updateDetails();
    cout<<"\n-------updated Details--------\n";
    b1.displaydetails();
}

