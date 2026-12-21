#pragma once
#include <string>
using namespace std;

class OrderLine {
private:
    string productId;
    string productName;
    double unitPrice;
    int quantityOrdered;
    int quantityReturned;

public:
    OrderLine();
    OrderLine(string prodId, string name, double price, int qty);

    // Setters
    void setProductId(string prodId);
    void setProductName(string name);
    void setUnitPrice(double price);
    void setQuantityOrdered(int qty);
    void setQuantityReturned(int qty);

    // Getters
    string getProductId() const;
    string getProductName() const;
    double getUnitPrice() const;
    int getQuantityOrdered() const;
    int getQuantityReturned() const;

    double lineTotal();                // unitPrice * quantityOrdered
    int returnableQty();               // quantityOrdered - quantityReturned
    bool addReturnedQty(int qty);      // false if qty <= 0 or qty > returnableQty()
};
