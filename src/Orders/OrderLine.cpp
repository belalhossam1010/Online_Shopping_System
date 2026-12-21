#include "OrderLine.h"

OrderLine::OrderLine() {
    productId = "";
    productName = "";
    unitPrice = 0.0;
    quantityOrdered = 0;
    quantityReturned = 0;
}

OrderLine::OrderLine(string prodId, string name, double price, int qty) {
    productId = prodId;
    productName = name;
    unitPrice = price;
    quantityOrdered = qty;
    quantityReturned = 0;
}

// Setters
void OrderLine::setProductId(string prodId) { this->productId = prodId; }
void OrderLine::setProductName(string name) { this->productName = name; }
void OrderLine::setUnitPrice(double price) { this->unitPrice = price; }
void OrderLine::setQuantityOrdered(int qty) { this->quantityOrdered = qty; }
void OrderLine::setQuantityReturned(int qty) { this->quantityReturned = qty; }

// Getters
string OrderLine::getProductId() const { return productId; }
string OrderLine::getProductName() const { return productName; }
double OrderLine::getUnitPrice() const { return unitPrice; }
int OrderLine::getQuantityOrdered() const { return quantityOrdered; }
int OrderLine::getQuantityReturned() const { return quantityReturned; }

double OrderLine::lineTotal() {
    return unitPrice * quantityOrdered;
}

int OrderLine::returnableQty() {
    return quantityOrdered - quantityReturned;
}

bool OrderLine::addReturnedQty(int qty) {
    if (qty <= 0 || qty > returnableQty()) {
        return false;
    }
    quantityReturned = quantityReturned + qty;
    return true;
}
