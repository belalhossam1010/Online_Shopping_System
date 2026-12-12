#include <string>
#include <User.h>
using namespace std;

class Admin : public User{
public :

    Admin(){}
    Admin(string id , string name , string email , string pw): User(id,name,email,pw) {};
    
    void displayInfo() const override{
        User::displayInfo();
    }
};