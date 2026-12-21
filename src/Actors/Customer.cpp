#include "Customer.h"
#include <iostream>
using namespace std;

Customer::Customer(){}

Customer::Customer(string id, string name ,string email , string pw , string phone , string address)
: User(id, name, email, pw), phone(phone), address(address) {}

string Customer::getPhone() const { return phone; }
void Customer::setPhone(string phone_) { phone = phone_; }

string Customer::getAddress() const { return address; }
void Customer::setAddress(string address_) { address = address_; }

// lazem 010 , 011 , 012 , w lazem 11 digits
bool Customer::isValidPhone(string phone) const{
    if(phone.length() < 11) return false;
    for(char c : phone){
        if( c < '0' || c > '9') return false;
    }
    if(phone[0] != '0' || phone[1] != '1') return false;

    char third = phone[2];
    return third == '1' || third == '2' || third == '0';
}

void Customer::displayInfo() const {
    User::displayInfo();
    cout << "Phone : "<< phone << endl;
    cout << "Address : "<< address << endl;
}
