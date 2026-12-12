#include "User.h"
using namespace std;

class User {
protected :
    string id;
    string name;
    string email;
    string password;

public :
    User(){}
    User(string id, string name, string email , string pw){
        this->id = id;
        this->name = name;
        this->email = email;
        this->password = pw;
    }

    string getId() const { return id; }
    void setId( string id_) { id = id_; }

    string getName() const { return name; }
    void setName( string name_) { name = name_; }

    void setEmail( string email_) { email = email_; }
    string getEmail() const { return email; }

    string getPassword() const { return password; }
    void setPassword( string password_) { password = password_; }
};