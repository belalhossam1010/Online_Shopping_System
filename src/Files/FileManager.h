#pragma once
#include <string>
#include "Product/ProductManager.h"
#include "UserManager.h"
#include "Orders/OrderManager.h"

using namespace std;

// FileManager: moves data between the linked lists and the 4 data files.
//
//   products.txt  P5101|Laptop bag|13|12|Bags|Padded laptop bag
//   users.txt     C|C5101|Customer One|one@test.com|pass123|01012345678|Cairo
//                 A|A1001|Admin|admin@shop.com|admin123
//   orders.txt    O|O5101|C5101|2026-12-21|2026-12-23|DELIVERED|TRK-0001
//                 L|P5101|Laptop bag|13|2|1        (lines of the order above)
//   returns.txt   COUNTERS|5104|1002|5113|5102|2|5102
//                 R|R5101|O5101|C5101|P5101|1|2026-12-24|13

class FileManager {
private:
    string productsFile;
    string usersFile;
    string ordersFile;
    string returnsCountersFile;   // returns + the ID counters

    bool loadProducts(ProductManager& pm);
    bool saveProducts(ProductManager& pm);
    bool loadUsers(UserManager& um);
    bool saveUsers(UserManager& um);
    bool loadOrders(OrderManager& om);
    bool saveOrders(OrderManager& om);
    bool loadReturnsAndCounters(OrderManager& om, ProductManager& pm, UserManager& um);
    bool saveReturnsAndCounters(OrderManager& om, ProductManager& pm, UserManager& um);

    void loadDefaultProducts(ProductManager& pm);
    void loadDefaultUsers(UserManager& um);

public:
    FileManager(string prodF, string userF, string ordF, string retF);

    // Returns false if any file was missing (defaults were used instead)
    bool loadAll(ProductManager& pm, UserManager& um, OrderManager& om);
    // Returns false if any file could not be written
    bool saveAll(ProductManager& pm, UserManager& um, OrderManager& om);
};