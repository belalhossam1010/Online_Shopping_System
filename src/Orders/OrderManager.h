#pragma once

#include <iostream>
#include <string>
#include "../LinkedList.h"
#include "../Utils.h"
#include "OrderStatus.h"
#include "OrderLine.h"
#include "Order.h"
#include "ReturnRecord.h"
#include "../Cart/Cart.h"
#include "../Cart/CartItem.h"
#include "../Product/Product.h"
#include "../Product/ProductManager.h"

using namespace std;

class OrderManager {
private:
    LinkedList<Order> orders;
    LinkedList<ReturnRecord> returns;
    int nextOrderNum;
    int nextTrackingNum;
    int nextReturnNum;

    string pad4(int n);
    Order* findOrder(string orderId);

public:
    OrderManager();

    Order* placeOrder(string custId, Cart& cart, ProductManager& pm);
    bool updateOrderStatus(string orderId);
    bool processReturn(string custId, string orderId, string prodId, int qty, ProductManager& pm);
    void displayCustomerReceipts(string custId);
    void trackOrder(string custId, string orderId);
    void customerOrderReport(string custId);
    void displayAllOrders();

    LinkedList<Order>& getOrders();
    LinkedList<ReturnRecord>& getReturns();

    // For FileManager: save/restore the ID counters
    int getNextOrderNum() const;
    void setNextOrderNum(int n);
    int getNextTrackingNum() const;
    void setNextTrackingNum(int n);
    int getNextReturnNum() const;
    void setNextReturnNum(int n);
};