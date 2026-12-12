#include "User.h"
#include "Customer.h";
#include <bits/stdc++.h>
using namespace std;

class Customer : public User{
private :
    string phone;
    string address;

public :

    Customer(){}

    Customer(string id, string name ,string email , string pw , string phone , string address)
    : User(id, name, email, pw), phone(phone), address(address) {}

    string getPhone() const { return phone; }
    void setPhone(string phone_) { phone = phone_; }

    string getAddress() const { return address; }
    void setAddress(string address_) { address = address_; }

    // lazem 010 , 011 , 012 , w lazem 11 digits
    bool isValidPhone(string phone) const{
        if(phone.length() < 11) return false;
        for(char c : phone){
            if( c < '0' || c > '9') return false;
        }
        if(phone[0] != '0' || phone[1] != '1') return false;

        char third = phone[2];
        return third == '1' || third == '2' || third == '0';
    }

    void displayInfo() const override {
        User::displayInfo();
        cout << "Phone : "<< phone << endl;
        cout << "Address : "<< address << endl;
    }
};