#include "Order.h"
#include "Utils.h"
#include <iostream>
#include <iomanip>

using namespace std;

Order::Order() {
    orderId = "";
    customerId = "";
    orderDate = "";
    deliveryDate = "";
    status = PLACED;
    trackingRef = "";
    grandTotal = 0.0;
}

Order::Order(string orderId, string custId, string orderDate, string trackingRef) {
    this->orderId = orderId;
    this->customerId = custId;
    this->orderDate = orderDate;
    this->deliveryDate = "";
    this->status = PLACED;          // every new order starts as PLACED
    this->trackingRef = trackingRef;
    this->grandTotal = 0.0;
}

// Setters
void Order::setOrderId(string id) { this->orderId = id; }
void Order::setCustomerId(string custId) { this->customerId = custId; }
void Order::setOrderDate(string date) { this->orderDate = date; }
void Order::setDeliveryDate(string date) { this->deliveryDate = date; }
void Order::setStatus(OrderStatus s) { this->status = s; }
void Order::setTrackingRef(string ref) { this->trackingRef = ref; }

// Getters
string Order::getOrderId() const { return orderId; }
string Order::getid() const { return orderId; }
string Order::getCustomerId() const { return customerId; }
string Order::getOrderDate() const { return orderDate; }
string Order::getDeliveryDate() const { return deliveryDate; }
OrderStatus Order::getStatus() const { return status; }
string Order::getTrackingRef() const { return trackingRef; }
double Order::getGrandTotal() const { return grandTotal; }
LinkedList<OrderLine>& Order::getLines() { return lines; }

void Order::addLine(const OrderLine& line) {
    OrderLine* existing = findLine(line.getProductId());
    if (existing != nullptr) {
        // product already in this order, so just increase its quantity
        existing->setQuantityOrdered(existing->getQuantityOrdered() + line.getQuantityOrdered());
    }
    else {
        lines.insertTail(line);
    }
    calculateTotal();
}

bool Order::advanceStatus(string currentDate) {
    if (status == DELIVERED) {
        return false;               // nothing after DELIVERED
    }

    if (status == SHIPPED) {
        // the next step is DELIVERED, so we record the delivery date
        if (!isValidDate(currentDate)) return false;
        if (daysBetween(orderDate, currentDate) < 0) return false;   // can't be delivered before it was ordered
        status = DELIVERED;
        deliveryDate = currentDate;
        return true;
    }

    if (status == PLACED) status = PROCESSING;
    else if (status == PROCESSING) status = SHIPPED;
    return true;
}

bool Order::canReturn(string currentDate) {
    if (status != DELIVERED) return false;
    if (!isValidDate(currentDate) || !isValidDate(deliveryDate)) return false;

    int days = daysBetween(deliveryDate, currentDate);
    if (days < 0 || days > RETURN_WINDOW_DAYS) return false;

    // at least one line must still have something to return
    Node<OrderLine>* curr = lines.getHead();
    while (curr != nullptr) {
        if (curr->data.returnableQty() > 0) return true;
        curr = curr->next;
    }
    return false;
}

double Order::calculateTotal() {
    double total = 0.0;
    Node<OrderLine>* curr = lines.getHead();
    while (curr != nullptr) {
        total = total + curr->data.lineTotal();
        curr = curr->next;
    }
    grandTotal = total;
    return grandTotal;
}

OrderLine* Order::findLine(string prodId) {
    Node<OrderLine>* curr = lines.getHead();
    while (curr != nullptr) {
        if (curr->data.getProductId() == prodId) {
            return &curr->data;
        }
        curr = curr->next;
    }
    return nullptr;
}

void Order::displayReceipt(LinkedList<ReturnRecord>& returns) {
    cout << "\n===================================================================\n";
    cout << "                            RECEIPT\n";
    cout << "===================================================================\n";
    cout << "Order ID     : " << orderId << "\n";
    cout << "Customer ID  : " << customerId << "\n";
    cout << "Order Date   : " << orderDate << "\n";
    cout << "Status       : " << statusToString(status) << "\n";
    cout << "Tracking Ref : " << trackingRef << "\n";
    if (status == DELIVERED) {
        cout << "Delivered On : " << deliveryDate << "\n";
    }
    cout << "-------------------------------------------------------------------\n";

    cout << left
        << setw(10) << "ID"
        << setw(22) << "Product Name"
        << setw(12) << "Unit Price"
        << setw(8) << "Qty"
        << setw(12) << "Subtotal" << "\n";
    cout << "-------------------------------------------------------------------\n";

    cout << fixed << setprecision(2);
    Node<OrderLine>* curr = lines.getHead();
    while (curr != nullptr) {
        cout << left
            << setw(10) << curr->data.getProductId()
            << setw(22) << curr->data.getProductName()
            << "$" << setw(11) << curr->data.getUnitPrice()
            << setw(8) << curr->data.getQuantityOrdered()
            << "$" << curr->data.lineTotal() << "\n";
        curr = curr->next;
    }

    cout << "-------------------------------------------------------------------\n";
    cout << right << setw(52) << "TOTAL: $" << calculateTotal() << "\n";

    // returns that belong to this order
    double totalRefund = 0.0;
    bool printedHeader = false;
    Node<ReturnRecord>* r = returns.getHead();
    while (r != nullptr) {
        if (r->data.getOrderId() == orderId) {
            if (!printedHeader) {
                cout << "-------------------------------------------------------------------\n";
                cout << "Returns:\n";
                printedHeader = true;
            }
            cout << left
                << "  " << setw(10) << r->data.getReturnId()
                << setw(10) << r->data.getProductId()
                << "x" << setw(6) << r->data.getQuantity()
                << setw(12) << r->data.getReturnDate()
                << "-$" << r->data.getRefundValue() << "\n";
            totalRefund = totalRefund + r->data.getRefundValue();
        }
        r = r->next;
    }

    if (printedHeader) {
        cout << right << setw(52) << "TOTAL REFUNDED: $" << totalRefund << "\n";
        cout << right << setw(52) << "NET PAID: $" << (grandTotal - totalRefund) << "\n";
    }
    cout << "===================================================================\n\n";
}
