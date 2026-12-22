#include "OrderManager.h"
#include <iomanip>

OrderManager::OrderManager() {
    nextOrderNum = 5101;
    nextTrackingNum = 1;
    nextReturnNum = 5101;
}

string OrderManager::pad4(int n) {
    string s = to_string(n);
    while (s.size() < 4) {
        s = "0" + s;
    }
    return s;
}

Order* OrderManager::findOrder(string orderId) {
    Node<Order>* cur = orders.getHead();
    while (cur != nullptr) {
        if (cur->data.getOrderId() == orderId) {
            return &cur->data;
        }
        cur = cur->next;
    }
    return nullptr;
}

Order* OrderManager::placeOrder(string custId, Cart& cart, ProductManager& pm) {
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



bool OrderManager::updateOrderStatus(string orderId) {
    Order* order = findOrder(orderId);
    if (order == nullptr) {
        cout << "No order " << orderId << "." << endl;
        return false;
    }

    cout << "Order " << orderId << " is currently " << statusToString(order->getStatus()) << endl;

    if (!order->advanceStatus(getToday())) {
        cout << "It is already Delivered, there is nothing after that." << endl;
        return false;
    }

    cout << "Order " << orderId << " is now " << statusToString(order->getStatus()) << endl;
    return true;
}
bool OrderManager::processReturn(string custId, string orderId, string prodId, int qty, ProductManager& pm) {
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

void OrderManager::displayCustomerReceipts(string custId) {
    Node<Order>* cur = orders.getHead();
    bool found = false;
    while (cur != nullptr) {
        if (cur->data.getCustomerId() == custId) {
            cur->data.displayReceipt(returns);
            found = true;
        }
        cur = cur->next;
    }
    if (!found) {
        cout << "No receipts found yet.\n";
    }
}

void OrderManager::trackOrder(string custId, string orderId) {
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

void OrderManager::customerOrderReport(string custId) {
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

LinkedList<Order>& OrderManager::getOrders() {
    return orders;
}

LinkedList<ReturnRecord>& OrderManager::getReturns() {
    return returns;
}

int OrderManager::getNextOrderNum() const { return nextOrderNum; }
void OrderManager::setNextOrderNum(int n) { nextOrderNum = n; }

int OrderManager::getNextTrackingNum() const { return nextTrackingNum; }
void OrderManager::setNextTrackingNum(int n) { nextTrackingNum = n; }

int OrderManager::getNextReturnNum() const { return nextReturnNum; }
void OrderManager::setNextReturnNum(int n) { nextReturnNum = n; }
void OrderManager::displayAllOrders() {
    if (orders.isEmpty()) {
        cout << "\n[ No orders yet. ]\n\n";
        return;
    }

    cout << "\n===================================================================\n";
    cout << left
        << setw(8) << "Order"
        << setw(10) << "Customer"
        << setw(14) << "Status"
        << setw(14) << "Tracking"
        << setw(10) << "Total" << "\n";
    cout << "-------------------------------------------------------------------\n";

    cout << fixed << setprecision(2);
    Node<Order>* cur = orders.getHead();
    while (cur != nullptr) {
        cout << left
            << setw(8) << cur->data.getOrderId()
            << setw(10) << cur->data.getCustomerId()
            << setw(14) << statusToString(cur->data.getStatus())
            << setw(14) << cur->data.getTrackingRef()
            << "$" << cur->data.getGrandTotal() << "\n";
        cur = cur->next;
    }
    cout << "===================================================================\n\n";
}