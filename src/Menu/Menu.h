#pragma once
#include "Product/ProductManager.h"
#include "Cart/Cart.h"
#include "Cart/CartItem.h"
#include "Product/Product.h"
#include "UserManager.h"
#include "Actors/Admin.h"

class Menu{
private:
    //members
    ProductManager& productMNGR; // lazem product manager w user manager by reference cuz main creates them and menu just uses them
    UserManager& userMNGR;
    Customer* currentCustomer; // must be pointers as they point to a linkedlist so a NULL means that no customer/admin is currently logged in
    Admin* currentAdmin;
    Cart sessionCart; // cart used lel current session

    //functions
    
};
