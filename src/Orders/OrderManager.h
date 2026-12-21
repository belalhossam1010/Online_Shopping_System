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
    int nextOrderNum = 5101;
    int nextTrackingNum = 1;
    int nextReturnNum = 5101;

    string pad4(int n) {
        string s = to_string(n);
        while (s.size() < 4) {
            s = "0" + s;
        }
        return s;
    }

    Order* findOrder(string orderId) {
        Node<Order>* cur = orders.getHead();
        while (cur != nullptr) {
            if (cur->data.getOrderId() == orderId) {
                return &cur->data;
            }
            cur = cur->next;
        }
        return nullptr;
    }
    public:
    Order* placeOrder(string custId, Cart& cart, ProductManager& pm) {
        if (cart.isEmpty()) {
            cout << "Cart is empty." << endl;
            return nullptr;
        }

        string id = "O" + to_string(nextOrderNum++);
        string trk = "TRK-" + pad4(nextTrackingNum++);
        Order order(id, custId, getToday(), trk);

        Node<CartItem>* cur = cart.getItems().getHead();
        while (cur != nullptr) {
            Product* p = pm.findProduct(cur->data.getProductId());
            if (p == nullptr) {
                cout << cur->data.getProductName() << " is no longer available." << endl;
                return nullptr;
            }
            order.addLine(OrderLine(cur->data.getProductId(), cur->data.getProductName(),
                                    cur->data.getUnitPrice(), cur->data.getQuantity()));
            cur = cur->next;
        }

        orders.insertTail(order);
        cart.getItems().clear();

        cout << "Order " << id << " placed. Tracking " << trk
             << ". Total " << order.getGrandTotal() << " EGP." << endl;
        return findOrder(id);
    }

    bool updateOrderStatus(string orderId) {
        Order* order = findOrder(orderId);
        if (order == nullptr) {
            cout << "No order " << orderId << "." << endl;
            return false;
        }
        if (!order->advanceStatus(getToday())) {
            cout << "Cannot move this order forward." << endl;
            return false;
        }
        cout << "Order " << orderId << " is now " << statusToString(order->getStatus()) << endl;
        return true;
    }
     bool processReturn(string custId, string orderId, string prodId, int qty, ProductManager& pm) {
        Order* order = findOrder(orderId);
        if (order == nullptr || order->getCustomerId() != custId) {
            cout << "No such order for you." << endl;
            return false;
        }
        if (!order->canReturn(getToday())) {
            cout << "Not delivered yet, or past the 14 days, or nothing left to return." << endl;
            return false;
        }
        OrderLine* line = order->findLine(prodId);
        if (line == nullptr) {
            cout << "Product not in this order." << endl;
            return false;
        }
        if (!line->addReturnedQty(qty)) {
            cout << "You can return 1 to " << line->returnableQty() << "." << endl;
            return false;
        }

        Product* p = pm.findProduct(prodId);
        if (p != nullptr) {
            p->increaseStock(qty);
        }

        string rid = "R" + to_string(nextReturnNum++);
        double refund = qty * line->getUnitPrice();
        returns.insertTail(ReturnRecord(rid, orderId, custId, prodId, qty, getToday(), refund));
        cout << "Refund " << refund << " EGP." << endl;
        return true;
    }

    void displayCustomerReceipts(string custId) {
        Node<Order>* cur = orders.getHead();
        while (cur != nullptr) {
            if (cur->data.getCustomerId() == custId) {
                cur->data.displayReceipt(returns);
            }
            cur = cur->next;
        }
    }

    void trackOrder(string custId, string orderId) {
        Order* order = findOrder(orderId);
        if (order == nullptr || order->getCustomerId() != custId) {
            cout << "No such order for you." << endl;
            return;
        }
        cout << "Tracking " << order->getTrackingRef() << ", "
             << statusToString(order->getStatus()) << endl;
        if (order->getStatus() == DELIVERED) {
            cout << "Delivered on " << order->getDeliveryDate() << endl;
        }
    }

    void customerOrderReport(string custId) {
        int total = 0;
        int delivered = 0;
        Node<Order>* cur = orders.getHead();
        while (cur != nullptr) {
            if (cur->data.getCustomerId() == custId) {
                total++;
                if (cur->data.getStatus() == DELIVERED) {
                    delivered++;
                }
            }
            cur = cur->next;
        }
        cout << custId << ": " << total << " orders, " << delivered << " delivered." << endl;
    }

    LinkedList<Order>& getOrders() { return orders; }
    LinkedList<ReturnRecord>& getReturns() { return returns; }
};