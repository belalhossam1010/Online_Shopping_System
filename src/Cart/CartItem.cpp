#include "CartItem.h"

CartItem::CartItem() {}
CartItem::CartItem(string prodId, string name, double price, int qty)
    : productId(prodId), productName(name), unitPrice(price), quantity(qty) {
}
// Setters
void CartItem::setProductId(string prodId) { this->productId = prodId; }
void CartItem::setProductName(string name) { this->productName = name; }
void CartItem::setUnitPrice(double price) { this->unitPrice = price; }
void CartItem::setQuantity(int qty) { this->quantity = qty; }

// Getters
string CartItem::getProductId() { return productId; }
string CartItem::getProductName() { return productName; }
double CartItem::getUnitPrice() { return unitPrice; }
int CartItem::getQuantity() { return quantity; }
string CartItem::getId() { return productId; } 

double CartItem::lineTotal() {
    return unitPrice * quantity;
}