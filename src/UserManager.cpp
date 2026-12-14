#pragma once
#include <bits/stdc++.h>
#include "Actors/Customer.h"
#include "Actors/Admin.h"
#include "LinkedList.h"


using namespace std;

class  UserManager {
private :
    LinkedList<Customer> customers;
    LinkedList<Admin> admins;
    int nextCustomerNum = 2001;
    int nextAdminNum= 1001;


public :

    UserManager(){}

    void addCustomer(const Customer& c) { 
        customers.insertTail(c); 
    }
    void addAdmin(const Admin& a){ 
        admins.insertTail(a); 
    }
    int getNextCustomerNum() const { 
        return nextCustomerNum; 
    }
    void setNextCustomerNum(int n) { 
        nextCustomerNum = n; 
    }

    int getNextAdminNum(){
        return nextAdminNum;
    }

    void setNextAdminNum(int n){
        nextAdminNum = n;
    }

    const LinkedList<Customer>& getCustomers() const {
        return customers; 
    }

    const LinkedList<Admin>& getAdmins() const {
        return admins; 
    }
    
    bool isEmailUnique(string email){
        Customer* customer = customers.findByEmail(email);
        Admin* admin = admins.findByEmail(email);
        if( customer == nullptr && admin == nullptr){
            return true;
        }
        return false;
    }

    Customer* registerCustomer(string name, string email 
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

    Customer* findCustomerById(string id){
       return customers.findById(id);
    }

    Customer* findCustomerByEmail(string email){
       return customers.findByEmail(email);
    }

    Customer* signInCustomer(string email , string pw){
        Customer* customer = findCustomerByEmail(email);

        if (customer != nullptr && customer->checkPassword(pw)){
            return customer;
        }
            
        return nullptr;
    }

    Admin* findAdminById(string id){
       return admins.findById(id);
    }

    Admin* findAdminByEmail(string email){
       return admins.findByEmail(email);
    }

    Admin* signInAdmin(string email , string pw){
        Admin* admin = findAdminByEmail(email);

        if (admin != nullptr && admin->checkPassword(pw)){
            return admin;
        }
            
        return nullptr;
    }

};