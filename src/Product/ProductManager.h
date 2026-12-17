#pragma once
#include <string>
#include "Product.h"
#include "LinkedList.h"

using namespace std;

class ProductManager {
private:
    LinkedList<Product> product;
    int nextProductNum = 1000;

public:
    ProductManager();

    Product* addproduct(string name, double price, int stock, string cat, string desc);
    bool adjustProduct(string id, string name, double price, int stock, string cat, string desc);
    bool deleteProduct(string id);
    Product* findProduct(string id);

    void displayAvailable();
    void lowStockReport(int threshold);
    void displayAll();
    void displayByCategory(string cat);
};