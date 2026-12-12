#include <string>
#include <User.h>
using namespace std;

class Admin{
public :

    Admin(){}
    Admin(string id , string name , string email , string pw){
        User(id,name,email,pw);
    }
};