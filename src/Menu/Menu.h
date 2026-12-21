#pragma once
#include "Product/ProductManager.h"
#include "Cart/Cart.h"
#include "UserManager.h"
#include "Actors/Admin.h"
#include "Actors/Customer.h"

class Menu{
private:
    //members
    ProductManager& productMNGR; // lazem product manager w user manager by reference cuz main creates them and menu just uses them
    UserManager& userMNGR;
    Customer* currentCustomer; // must be pointers as they point to a linkedlist so a NULL means that no customer/admin is currently logged in
    Admin* currentAdmin;
    Cart sessionCart; // cart used lel current session

    //functions - EL MAIN FLOW
    void showMainMenu();
    void showCustomerMenu();
    void showAdminMenu();
    void handleCustomerAuth(); // sign in aw register
    void handleAdminAuth(); // sing in only

    //functions lel customer

    void handleAddToCart();
    void handleViewCart();
    void handleCheckout();
    void handleReturn();
    void handleTrackOrder();

    //funcitons for the admin

    void handleAddProduct();
    void handleAdjustProduct();
    void handleDeleteProduct();
    void handleLowStockReport();
    void handleCustomerOrderReport();
    void handleUpdateOrderStatus();

    public:
    Menu(ProductManager& pm, UserManager& um);

    void run();

    


};
