#pragma once
#include <string>
using namespace std;

class User {
protected:
    string id;
    string name;
    string email;
    string password;

public:
    User();
    User(string id, string name, string email, string pw);

    string getId() const;
    void setId(string id_);

    string getName() const;
    void setName(string name_);

    string getEmail() const;
    void setEmail(string email_);

    string getPassword() const;
    void setPassword(string password_);
};

