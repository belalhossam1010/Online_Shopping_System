#include "FileManager.h"
#include "Utils.h"
#include <fstream>
#include <filesystem>
#include <iostream>
using namespace std;


//  Constructor
FileManager::FileManager(string prodF, string userF, string ordF, string retF)
    : productsFile(prodF), usersFile(userF), ordersFile(ordF), returnsCountersFile(retF) {}

//  loadAll / saveAll

bool FileManager::loadAll(ProductManager& pm, UserManager& um, OrderManager& om) {
    bool allFound = true;

    if (!loadProducts(pm)) { loadDefaultProducts(pm); allFound = false; }
    if (!loadUsers(um))    { loadDefaultUsers(um);    allFound = false; }
    if (!loadOrders(om))   allFound = false;           // no default orders
    if (!loadReturnsAndCounters(om, pm, um)) allFound = false;

    return allFound;
}


bool FileManager::saveAll(ProductManager& pm, UserManager& um, OrderManager& om) {
    // Make sure the data folder exists (first run).
    filesystem::path folder = filesystem::path(productsFile).parent_path();
    if (!folder.empty()) {
        error_code ec;
        filesystem::create_directories(folder, ec);
    }

    bool ok = true;
    ok = saveProducts(pm) && ok;
    ok = saveUsers(um) && ok;
    ok = saveOrders(om) && ok;
    ok = saveReturnsAndCounters(om, pm, um) && ok;
    return ok;
}






//  Products:  id|name|price|stock|category|description

bool FileManager::loadProducts(ProductManager& pm) {
    ifstream in(productsFile);
    if (!in) return false;            

    string line, f[6];
    while (getline(in, line)) {
        line = trim(line);
        if (line.empty()) continue;
        if (splitLine(line, f, 6) != 6) continue;   
        pm.addProduct(Product(f[0], f[1], stod(f[2]), stoi(f[3]), f[4], f[5]));
    }
    return true;
}


bool FileManager::saveProducts(ProductManager& pm) {
    ofstream out(productsFile);                  
    if (!out) return false;

    Node<Product>* cur = pm.getProducts().getHead();
    while (cur != nullptr) {
        Product& p = cur->data;
        out << p.getId() << '|' << p.getName() << '|' << p.getPrice() << '|'
            << p.getStock() << '|' << p.getCategory() << '|' << p.getDescription() << '\n';
        cur = cur->next;
    }
    return true;
}




//  Users:  C|id|name|email|password|phone|address
//          A|id|name|email|password


bool FileManager::loadUsers(UserManager& um) {
    ifstream in(usersFile);
    if (!in) return false;

    string line, f[7];
    while (getline(in, line)) {
        line = trim(line);
        if (line.empty()) continue;
        int n = splitLine(line, f, 7);
        if (f[0] == "C" && n == 7)
            um.addCustomer(Customer(f[1], f[2], f[3], f[4], f[5], f[6]));
        else if (f[0] == "A" && n == 5)
            um.addAdmin(Admin(f[1], f[2], f[3], f[4]));
    }
    return true;
}

bool FileManager::saveUsers(UserManager& um) {
    ofstream out(usersFile);
    if (!out) return false;

    Node<Customer>* c = um.getCustomers().getHead();
    while (c != nullptr) {
        const Customer& x = c->data;
        out << "C|" << x.getId() << '|' << x.getName() << '|' << x.getEmail() << '|'
            << x.getPassword() << '|' << x.getPhone() << '|' << x.getAddress() << '\n';
        c = c->next;
    }

    Node<Admin>* a = um.getAdmins().getHead();
    while (a != nullptr) {
        const Admin& x = a->data;
        out << "A|" << x.getId() << '|' << x.getName() << '|' << x.getEmail() << '|'
            << x.getPassword() << '\n';
        a = a->next;
    }
    return true;
}


//  Orders:  O|orderId|customerId|orderDate|deliveryDate|status|trackingRef
//           L|productId|name|unitPrice|qtyOrdered|qtyReturned
//  Every L line belongs to the O line above it


bool FileManager::loadOrders(OrderManager& om) {
    ifstream in(ordersFile);
    if (!in) return false;

    Order current;
    bool haveOrder = false;
    string line, f[7];

    while (getline(in, line)) {
        line = trim(line);
        if (line.empty()) continue;
        int n = splitLine(line, f, 7);

        if (f[0] == "O" && n == 7) {
            // A new order starts so store the previous one first
            if (haveOrder) om.getOrders().insertTail(current);

            OrderStatus s;
            if (!statusFromString(f[5], s)) s = PLACED;   // unknown text , safe default
            current = Order(f[1], f[2], f[3], f[6]);
            current.setDeliveryDate(f[4]);
            current.setStatus(s);
            haveOrder = true;
        }
        else if (f[0] == "L" && n == 6 && haveOrder) {
            current.addLine(OrderLine(f[1], f[2], stod(f[3]), stoi(f[4])));
            current.findLine(f[1])->setQuantityReturned(stoi(f[5]));
        }
    }
    if (haveOrder) om.getOrders().insertTail(current);   // the last order
    return true;
}

bool FileManager::saveOrders(OrderManager& om) {
    ofstream out(ordersFile);
    if (!out) return false;

    Node<Order>* o = om.getOrders().getHead();
    while (o != nullptr) {
        Order& ord = o->data;
        out << "O|" << ord.getOrderId() << '|' << ord.getCustomerId() << '|'
            << ord.getOrderDate() << '|' << ord.getDeliveryDate() << '|'
            << statusToString(ord.getStatus()) << '|' << ord.getTrackingRef() << '\n';

        Node<OrderLine>* l = ord.getLines().getHead();
        while (l != nullptr) {
            const OrderLine& ln = l->data;
            out << "L|" << ln.getProductId() << '|' << ln.getProductName() << '|'
                << ln.getUnitPrice() << '|' << ln.getQuantityOrdered() << '|'
                << ln.getQuantityReturned() << '\n';
            l = l->next;
        }
        o = o->next;
    }
    return true;
}




//  Returns + counters
//  COUNTERS|customer|admin|product|order|tracking|return
//  R|returnId|orderId|customerId|productId|qty|date|refund

bool FileManager::loadReturnsAndCounters(OrderManager& om, ProductManager& pm, UserManager& um) {
    ifstream in(returnsCountersFile);
    if (!in) return false;

    string line, f[8];
    while (getline(in, line)) {
        line = trim(line);
        if (line.empty()) continue;
        int n = splitLine(line, f, 8);

        if (f[0] == "COUNTERS" && n == 7) {
            // Restore the counters so new IDs never repeat old ones
            um.setNextCustomerNum(stoi(f[1]));
            um.setNextAdminNum(stoi(f[2]));
            pm.setNextProductNum(stoi(f[3]));
            om.setNextOrderNum(stoi(f[4]));
            om.setNextTrackingNum(stoi(f[5]));
            om.setNextReturnNum(stoi(f[6]));
        }
        else if (f[0] == "R" && n == 8) {
            om.getReturns().insertTail(ReturnRecord(f[1], f[2], f[3], f[4],
                                                    stoi(f[5]), f[6], stod(f[7])));
        }
    }
    return true;
}



bool FileManager::saveReturnsAndCounters(OrderManager& om, ProductManager& pm, UserManager& um) {
    ofstream out(returnsCountersFile);
    if (!out) return false;

    out << "COUNTERS|" << um.getNextCustomerNum() << '|' << um.getNextAdminNum() << '|'
        << pm.getNextProductNum() << '|' << om.getNextOrderNum() << '|'
        << om.getNextTrackingNum() << '|' << om.getNextReturnNum() << '\n';

    Node<ReturnRecord>* r = om.getReturns().getHead();
    while (r != nullptr) {
        const ReturnRecord& x = r->data;
        out << "R|" << x.getReturnId() << '|' << x.getOrderId() << '|' << x.getCustomerId() << '|'
            << x.getProductId() << '|' << x.getQuantity() << '|' << x.getReturnDate() << '|'
            << x.getRefundValue() << '\n';
        r = r->next;
    }
    return true;
}







//  Default data (first run, when the files don't exist yet)

void FileManager::loadDefaultProducts(ProductManager& pm) {
    // The 12 products that were in the sheet
    pm.addProduct(Product("P5101", "Laptop bag",     13, 12, "Bags",        "Padded laptop bag"));
    pm.addProduct(Product("P5102", "Water bottle",   16, 19, "Kitchen",     "1L reusable bottle"));
    pm.addProduct(Product("P5103", "Desk lamp",      19, 26, "Office",      "LED desk lamp"));
    pm.addProduct(Product("P5104", "Wireless mouse", 22,  9, "Electronics", "2.4GHz wireless mouse"));
    pm.addProduct(Product("P5105", "Notebook",       25, 16, "Stationery",  "A5 lined notebook"));
    pm.addProduct(Product("P5106", "Headphones",     28, 23, "Electronics", "Over-ear headphones"));
    pm.addProduct(Product("P5107", "Backpack",       31,  6, "Bags",        "School backpack"));
    pm.addProduct(Product("P5108", "Phone stand",    34, 13, "Office",      "Adjustable phone stand"));
    pm.addProduct(Product("P5109", "USB hub",        37, 20, "Electronics", "4-port USB hub"));
    pm.addProduct(Product("P5110", "Travel mug",     40, 27, "Kitchen",     "Insulated travel mug"));
    pm.addProduct(Product("P5111", "Desk organizer", 43, 10, "Office",      "Wooden desk organizer"));
    pm.addProduct(Product("P5112", "Keyboard",       46, 17, "Electronics", "Full-size keyboard"));
    pm.setNextProductNum(5113);
}

void FileManager::loadDefaultUsers(UserManager& um) {
    // Fictional test accounts
    um.addAdmin(Admin("A1001", "Admin", "admin@shop.com", "admin123"));
    um.addCustomer(Customer("C5101", "Customer One",   "one@test.com",   "pass123", "01012345678", "Cairo"));
    um.addCustomer(Customer("C5102", "Customer Two",   "two@test.com",   "pass123", "01112345678", "Giza"));
    um.addCustomer(Customer("C5103", "Customer Three", "three@test.com", "pass123", "01212345678", "Alexandria"));
    um.setNextAdminNum(1002);
    um.setNextCustomerNum(5104);
}