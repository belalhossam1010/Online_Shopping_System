#pragma once
#include <string>
using namespace std;

class Customer {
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
};