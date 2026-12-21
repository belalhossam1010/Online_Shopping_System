#pragma once
#include <string>
#include "User.h"
using namespace std;

class Admin : public User{
public :

    Admin();
    virtual ~Admin();
    Admin(string id , string name , string email , string pw);

    void displayInfo() const override;
};