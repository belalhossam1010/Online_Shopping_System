#pragma once
#include <string>
#include "User.h"
using namespace std;

class Customer : public User{
private:
    string phone;
    string address;

public:
    Customer();
    Customer(string id, string name ,string email , string pw , string phone , string address);

    string getPhone() const;
    void setPhone(string phone_);

    string getAddress() const;
    void setAddress(string address_);

    bool isValidPhone(string) const;
    void displayInfo() const override;
}; 