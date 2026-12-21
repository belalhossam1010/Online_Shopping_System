#include "User.h"
#include <iostream>
using namespace std;

User::User(){}

User::~User(){}

User::User(string id, string name, string email , string pw){
    this->id = id;
    this->name = name;
    this->email = email;
    this->password = pw;
}

string User::getId() const { return id; }
void User::setId( string id_) { id = id_; }

string User::getName() const { return name; }
void User::setName( string name_) { name = name_; }

void User::setEmail( string email_) { email = email_; }
string User::getEmail() const { return email; }

string User::getPassword() const { return password; }
void User::setPassword( string password_) { password = password_; }

bool User::checkPassword(string pw) const{
    return pw == password;
}

bool User::isValidEmail(string email)const{
    // npos yaany "not found" , da a special type of return value of find()

    if(email.find(' ') != string::npos ) return false; // no spaces

    // size_t howa integer type that cant be negative
    size_t at = email.find('@');
    if(at == string::npos || at == 0) return false;
    if (email.rfind('@') != at) return false;  // only one @

    if(email.find('.', at + 1) == string::npos) return false;
    if(email[at+1] == '.' || email.back() == '.') return false;

    return true;
}

void User::displayInfo() const{
    cout << "ID : " << id << endl;
    cout << "Name : "<< name << endl;
    cout << "Email : "<< email << endl;
}