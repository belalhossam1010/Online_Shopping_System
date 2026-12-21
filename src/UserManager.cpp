#include "UserManager.h"
#include <iostream>
using namespace std;

// (The constructor is "= default" in UserManager.h, so it isn't written here.)

void UserManager::addCustomer(const Customer& c) { 
    customers.insertTail(c); 
}
void UserManager::addAdmin(const Admin& a){ 
    admins.insertTail(a); 
}
int UserManager::getNextCustomerNum() const { 
    return nextCustomerNum; 
}
void UserManager::setNextCustomerNum(int n) { 
    nextCustomerNum = n; 
}

int UserManager::getNextAdminNum() const {
    return nextAdminNum;
}

void UserManager::setNextAdminNum(int n){
    nextAdminNum = n;
}

const LinkedList<Customer>& UserManager::getCustomers() const {
    return customers; 
}

const LinkedList<Admin>& UserManager::getAdmins() const {
    return admins; 
}

bool UserManager::isEmailUnique(string email){
    Customer* customer = customers.findByEmail(email);
    Admin* admin = admins.findByEmail(email);
    if( customer == nullptr && admin == nullptr){
        return true;
    }
    return false;
}

Customer* UserManager::registerCustomer(string name, string email 
    , string pw , string phone , string addr) {

    Customer customer;

    if(name.empty() || addr.empty() || pw.length() < 6){
        return nullptr;
    }
    if (!customer.isValidEmail(email) || !isEmailUnique(email)){
        return nullptr;
    }
    if(!customer.isValidPhone(phone)){
        return nullptr;
    }

    string newId = "C" + to_string(nextCustomerNum);
    customer.setId(newId );
    customer.setName(name);
    customer.setEmail(email);
    customer.setPassword(pw);
    customer.setPhone(phone);
    customer.setAddress(addr);

    customers.insertTail(customer);
    nextCustomerNum++;

    return customers.findById(newId);
}

Customer* UserManager::findCustomerById(string id){
   return customers.findById(id);
}

Customer* UserManager::findCustomerByEmail(string email){
   return customers.findByEmail(email);
}

Customer* UserManager::signInCustomer(string email , string pw){
    Customer* customer = findCustomerByEmail(email);

    if (customer != nullptr && customer->checkPassword(pw)){
        return customer;
    }
        
    return nullptr;
}

Admin* UserManager::findAdminById(string id){
   return admins.findById(id);
}

Admin* UserManager::findAdminByEmail(string email){
   return admins.findByEmail(email);
}

Admin* UserManager::signInAdmin(string email , string pw){
    Admin* admin = findAdminByEmail(email);

    if (admin != nullptr && admin->checkPassword(pw)){
        return admin;
    }
        
    return nullptr;
}