#include <string>
#include "User.h"
#include "Customer.h";
using namespace std;

class Customer{
private :
    string phone;
    string address;

public :

    Customer(){}

    Customer(string id, string name ,string email , string pw , string phone , string address){
        User(id,name,email,pw);
        this->phone = phone;
        this->address = address;
    }

    string getPhone() const { return phone; }
    void setPhone(string phone_) { phone = phone_; }

    string getAddress() const { return address; }
    void setAddress(string address_) { address = address_; }

};