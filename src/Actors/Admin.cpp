#include "Admin.h"
#include <iostream>
using namespace std;

Admin::Admin(){}

Admin::~Admin(){}

Admin::Admin(string id , string name , string email , string pw): User(id,name,email,pw) {}

void Admin::displayInfo() const{
    User::displayInfo();
}
