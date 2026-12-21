#pragma once
#include <string>
#include "OrderStatus.h"
#include "OrderLine.h"
#include "ReturnRecord.h"
#include "LinkedList.h"

using namespace std;

// Items can only be returned within this many days after delivery.
const int RETURN_WINDOW_DAYS = 14;

class Order {
private:
    string orderId;
    string customerId;
    string orderDate;
    string deliveryDate;            // empty until the order is DELIVERED
    OrderStatus status;
    string trackingRef;
    LinkedList<OrderLine> lines;    // 1..* OrderLine
    double grandTotal;

public:
    Order();
    Order(string orderId, string custId, string orderDate, string trackingRef);

    // Setters
    void setOrderId(string id);
    void setCustomerId(string custId);
    void setOrderDate(string date);
    void setDeliveryDate(string date);
    void setStatus(OrderStatus s);
    void setTrackingRef(string ref);

    // Getters
    string getOrderId() const;
    string getId() const;
    string getCustomerId() const;
    string getOrderDate() const;
    string getDeliveryDate() const;
    OrderStatus getStatus() const;
    string getTrackingRef() const;
    double getGrandTotal() const;
    LinkedList<OrderLine>& getLines();

    void addLine(const OrderLine& line);        // same product twice -> quantities are merged
    bool advanceStatus(string currentDate);     // PLACED -> PROCESSING -> SHIPPED -> DELIVERED
    bool canReturn(string currentDate);         // delivered, inside the return window, something left to return
    double calculateTotal();                    // recalculates and stores grandTotal
    OrderLine* findLine(string prodId);         // nullptr if not found
    void displayReceipt(LinkedList<ReturnRecord>& returns);
};
