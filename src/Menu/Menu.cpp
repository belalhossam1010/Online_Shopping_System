#include "Menu.h"
#include "Utils.h"
#include <iostream>
using namespace std;

//constructor

Menu::Menu(ProductManager& pm, UserManager& um, OrderManager& om, FileManager& fm)
    : productMNGR(pm), userMNGR(um), orderMNGR(om), fileMNGR(fm),
      currentCustomer(nullptr), currentAdmin(nullptr) 
      {
      }


void Menu::run() {
    showMainMenu();
}


//helpers
void Menu::printHeader(const string& title) {
    cout << "\n==============================\n"
         << "  " << title << "\n"
         << "==============================\n";
}

void Menu::save() {
    // Called after every successful change so data survives even if the
    // program is closed without choosing Exit
    if (!fileMNGR.saveAll(productMNGR, userMNGR, orderMNGR))
        cout << "Warning: could not save data to files.\n";
}



//main menu

void Menu::showMainMenu() {
    while (true) {
        printHeader("ONLINE SHOPPING SYSTEM");
        cout << "1. Customer\n"
             << "2. Admin\n"
             << "0. Exit\n";
        int choice = readInt("Choose: ", 0, 2);

        switch (choice) {
            case 1: handleCustomerAuth(); break;
            case 2: handleAdminAuth();    break;
            case 0:
                save();
                cout << "Data saved. Thank you for using the system. Goodbye!\n";
                return;
        }
    }
}

//customer , sign in w register

void Menu::handleCustomerAuth() {
    printHeader("CUSTOMER");
    cout << "1. Sign in\n"
         << "2. Register\n"
         << "0. Back\n";
    int choice = readInt("Choose: ", 0, 2);

    if (choice == 1) handleSignIn();
    else if (choice == 2) handleRegister();
    else return;

    // Only open the customer menu if sign in or register succeeded
    if (currentCustomer != NULL) {
        cout << "Welcome, " << currentCustomer->getName() << "!\n";
        showCustomerMenu();
    }
}

void Menu::handleSignIn() {
    string email = readText("Email: ");
    string password    = readText("Password: ");
    currentCustomer = userMNGR.signInCustomer(email, password);
    if (currentCustomer == NULL)
        cout << "Invalid email or password.\n";
}


void Menu::handleRegister() {
    // A temporary Customer lets us use its validation functions 3ashan na3rf el user 8altan fi eh bzbt fel register
    Customer checker;

    string name  = readText("Full name: ");

    string email = readText("Email: ");
    if (!checker.isValidEmail(email)) {
        cout << "Invalid email format.\n";
        return;
    }
    if (!userMNGR.isEmailUnique(email)) {
        cout << "This email is already registered.\n";
        return;
    }

    string pw = readText("Password (at least 6 characters): ");
    if (pw.length() < 6) {
        cout << "Password is too short.\n";
        return;
    }

    string phone = readText("Phone (11 digits, starts with 010/011/012): ");
    if (!checker.isValidPhone(phone)) {
        cout << "Invalid phone number.\n";
        return;
    }

    string addr = readText("Address: ");

    // assigns the new ID automatically.
    currentCustomer = userMNGR.registerCustomer(name, email, pw, phone, addr);
    if (currentCustomer == nullptr) {
        cout << "Registration failed.\n";
        return;
    }
    save();
    cout << "Registered successfully! Your customer ID is "
         << currentCustomer->getId() << ".\n";
}


//customer MENU

void Menu::showCustomerMenu() {
    while (true) {
        printHeader("CUSTOMER MENU");
        cout << "1. Display products\n"
            << "2. Add product to cart\n"
            << "3. View / edit cart\n"
            << "4. Checkout\n"
            << "5. Return a product\n"
            << "6. Display my receipts\n"
            << "7. Track an order\n"
            << "8. Display product by category\n"
            << "0. Log out\n";
        int choice = readInt("Choose: ", 0, 8);

        switch (choice) {
            case 1: productMNGR.displayAvailable(); break;   // only stock > 0
            case 2: handleAddToCart();              break;
            case 3: handleViewCart();               break;
            case 4: handleCheckout();               break;
            case 5: handleReturn();                 break;
            case 6: orderMNGR.displayCustomerReceipts(currentCustomer->getId()); break;
            case 7: handleTrackOrder();             break;
            case 8: {
                string cat = readText("Category: ");
                productMNGR.displayByCategory(cat);
                break;
            }
            case 0:
                handleCustomerLogout();
                return;                             // back to the main menu
        }
    }
}

void Menu::handleAddToCart() {
    string id = readText("Product ID: ");
    Product* p = productMNGR.findProduct(id);
    if (p == nullptr || p->getStock() == 0) {
        cout << "Product not found or out of stock.\n";
        return;
    }
    int qty = readInt("Quantity: ", 1, 1000000);

    // addItem checks the stock itself and decreases stock
    if (sessionCart.addItem(p, qty))
        cout << qty << " x " << p->getName() << " added to cart.\n";
    else
        cout << "Not enough stock. Only " << p->getStock() << " available.\n";
}

void Menu::handleViewCart() {
    sessionCart.viewCart();
    if (sessionCart.isEmpty()) return;

    if (readYesNo("Remove an item?")) {
        string id = readText("Product ID to remove: ");
        // removeItem gives the reserved stock back
        if (sessionCart.removeItem(id, productMNGR))
            cout << "Item removed.\n";
        else
            cout << "That product is not in your cart.\n";
    }
}

void Menu::handleCheckout() {
    if (sessionCart.isEmpty()) {
        cout << "Your cart is empty.\n";
        return;
    }
    sessionCart.viewCart();
    if (!readYesNo("Confirm order?")) return;

    // placeOrder creates the order (status PLACED + tracking ref) and
    // empties the cart and prints the result itself
        if (orderMNGR.placeOrder(currentCustomer->getId(), sessionCart, productMNGR) != nullptr)
        save();
}

void Menu::handleReturn() {
    orderMNGR.displayCustomerReceipts(currentCustomer->getId());
    string orderId = readText("Order ID: ");
    string prodId  = readText("Product ID to return: ");
    int qty        = readInt("Quantity to return: ", 1, 1000000);

        if (orderMNGR.processReturn(currentCustomer->getId(), orderId, prodId, qty, productMNGR))
        save();
}

void Menu::handleTrackOrder() {
    string orderId = readText("Order ID: ");
    orderMNGR.trackOrder(currentCustomer->getId(), orderId);   // prints status + tracking
}

void Menu::handleCustomerLogout() {
    // Items still in the cart had their stock reserved y3ny give it back.
    if (!sessionCart.isEmpty())
        sessionCart.clearCart(productMNGR);
    currentCustomer = nullptr;
    cout << "\nLogged out.\n";
}




//Admin

void Menu::handleAdminAuth() {
    printHeader("ADMIN SIGN IN");
    string email = readText("Email: ");
    string pw    = readText("Password: ");
    currentAdmin = userMNGR.signInAdmin(email, pw);
    if (currentAdmin == nullptr) {
        cout << "Access denied: invalid credentials.\n";
        return;
    }
    cout << "Welcome, " << currentAdmin->getName() << "!\n";
    showAdminMenu();
}

void Menu::showAdminMenu() {
    while (true) {
        printHeader("ADMIN MENU");
        cout << "1. Display all products\n"
             << "2. Add product\n"
             << "3. Adjust product\n"
             << "4. Delete product\n"
             << "5. Low-stock report\n"
             << "6. Display all orders\n"
             << "7. Customer order report\n"
             << "8. Update order status\n"
             << "9. Display product by category\n"
             << "0. Log out\n";
        int choice = readInt("Choose: ", 0, 9);

        switch (choice) {
            case 1: productMNGR.displayAll();      break;
            case 2: handleAddProduct();            break;
            case 3: handleAdjustProduct();         break;
            case 4: handleDeleteProduct();         break;
            case 5: handleLowStockReport();        break;
            case 6: handleDisplayAllOrders();      break;
            case 7: handleCustomerOrderReport();   break;
            case 8: handleUpdateOrderStatus();     break;
            case 9: {
                string cat = readText("Category: ");
                productMNGR.displayByCategory(cat);
                break;
            }
            case 0:
                currentAdmin = nullptr;
                cout << "\nLogged out.\n";
                return;
        }
    }
}

void Menu::handleAddProduct() {
    string name  = readText("Name: ");
    double price = readDouble("Price (EGP): ", 0.01);
    int stock    = readInt("Stock: ", 0, 1000000);
    string cat   = readText("Category: ");
    string desc  = readText("Description: ");

    Product* p = productMNGR.addproduct(name, price, stock, cat, desc);   // auto ID
    if (p == nullptr) {
        cout << "Could not add the product.\n";
        return;
    }
    save();
    cout << "Product added with ID " << p->getId() << ".\n";
}

void Menu::handleAdjustProduct() {
    string id = readText("Product ID: ");
    Product* p = productMNGR.findProduct(id);
    if (p == nullptr) {
        cout << "Product not found.\n";
        return;
    }
    cout << "Current details:\n";
    p->displayProduct();

    cout << "\nEnter the new details:\n";
    string name  = readText("Name: ");
    double price = readDouble("Price (EGP): ", 0.01);
    int stock    = readInt("Stock: ", 0, 1000000);
    string cat   = readText("Category: ");
    string desc  = readText("Description: ");

    if (productMNGR.adjustProduct(id, name, price, stock, cat, desc)) {
        save();
        cout << "Product updated.\n";
    } else
        cout << "Update failed.\n";
}

void Menu::handleDeleteProduct() {
    string id = readText("Product ID: ");
    Product* p = productMNGR.findProduct(id);
    if (p == nullptr) {
        cout << "Product not found.\n";
        return;
    }
    p->displayProduct();
    if (!readYesNo("\nDelete this product?")) return;

    if (productMNGR.deleteProduct(id)) {
        save();
        cout << "Product deleted.\n";
    } else
        cout << "Delete failed.\n";
}

void Menu::handleLowStockReport() {
    int threshold = readInt("Show products with stock below: ", 1, 1000000);
    productMNGR.lowStockReport(threshold);
}

void Menu::handleCustomerOrderReport() {
    string custId = readText("Customer ID: ");
    if (userMNGR.findCustomerById(custId) == nullptr) {
        cout << "Customer not found.\n";
        return;
    }
    orderMNGR.customerOrderReport(custId);
}

void Menu::handleUpdateOrderStatus() {
    orderMNGR.displayAllOrders();

    string orderId = readText("Order ID: ");
    if (orderMNGR.updateOrderStatus(orderId))
        save();
}

void Menu::handleDisplayAllOrders() {
    orderMNGR.displayAllOrders();
}


