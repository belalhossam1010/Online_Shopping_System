#pragma once
#include <string>
#include "Actors/Customer.h"
#include "Actors/Admin.h"
#include "LinkedList.h"
using namespace std;

class UserManager {
private:
    LinkedList<Customer> customers;
    LinkedList<Admin> admins;
    int nextCustomerNum = 2001;
    int nextAdminNum = 1001;

public:
    UserManager() = default;

    // Loading and saving
    void addCustomer(const Customer& c);
    void addAdmin(const Admin& a);
    int getNextCustomerNum() const;
    void setNextCustomerNum(int n);
    int getNextAdminNum() const;
    void setNextAdminNum(int n);
    const LinkedList<Customer>& getCustomers() const;
    const LinkedList<Admin>& getAdmins() const;

    // Customers
    bool isEmailUnique(string email);
    Customer* registerCustomer(string name, string email, string pw,
                               string phone, string addr);
    Customer* findCustomerById(string id);
    Customer* findCustomerByEmail(string email);
    Customer* signInCustomer(string email, string pw);

    // Admins
    Admin* findAdminById(string id);
    Admin* findAdminByEmail(string email);
    Admin* signInAdmin(string email, string pw);
};