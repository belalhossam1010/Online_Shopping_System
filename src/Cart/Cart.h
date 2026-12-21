#pragma once
#include <string>
#include "CartItem.h"
#include "LinkedList.h"
#include "Product.h"
#include "ProductManager.h"

using namespace std;

class Cart {
private:
    LinkedList<CartItem> items;

public:
    bool isEmpty();
    void clearCart(ProductManager& pm);
    bool addItem(Product* product, int qty);
    void viewCart();
    double calculateTotal();
    bool removeItem(string productId, ProductManager& pm);
    LinkedList<CartItem>& getItems() { return items; }
};