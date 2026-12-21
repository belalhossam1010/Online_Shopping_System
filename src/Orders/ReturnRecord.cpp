#include "ReturnRecord.h"
#include <iostream>
#include <iomanip>

using namespace std;

ReturnRecord::ReturnRecord() {
    returnId = "";
    orderId = "";
    customerId = "";
    productId = "";
    quantity = 0;
    returnDate = "";
    refundValue = 0.0;
}

ReturnRecord::ReturnRecord(string retId, string ordId, string custId, string prodId,
                           int qty, string date, double refund) {
    returnId = retId;
    orderId = ordId;
    customerId = custId;
    productId = prodId;
    quantity = qty;
    returnDate = date;
    refundValue = refund;
}

// Setters
void ReturnRecord::setReturnId(string retId) { this->returnId = retId; }
void ReturnRecord::setOrderId(string ordId) { this->orderId = ordId; }
void ReturnRecord::setCustomerId(string custId) { this->customerId = custId; }
void ReturnRecord::setProductId(string prodId) { this->productId = prodId; }
void ReturnRecord::setQuantity(int qty) { this->quantity = qty; }
void ReturnRecord::setReturnDate(string date) { this->returnDate = date; }
void ReturnRecord::setRefundValue(double refund) { this->refundValue = refund; }

// Getters
string ReturnRecord::getReturnId() const { return returnId; }
string ReturnRecord::getOrderId() const { return orderId; }
string ReturnRecord::getid() const { return returnId; }
string ReturnRecord::getCustomerId() const { return customerId; }
string ReturnRecord::getProductId() const { return productId; }
int ReturnRecord::getQuantity() const { return quantity; }
string ReturnRecord::getReturnDate() const { return returnDate; }
double ReturnRecord::getRefundValue() const { return refundValue; }

void ReturnRecord::display() {
    cout << "Return ID   : " << returnId << "\n";
    cout << "Order ID    : " << orderId << "\n";
    cout << "Customer ID : " << customerId << "\n";
    cout << "Product ID  : " << productId << "\n";
    cout << "Quantity    : " << quantity << "\n";
    cout << "Return Date : " << returnDate << "\n";
    cout << fixed << setprecision(2);
    cout << "Refund      : $" << refundValue << "\n";
}
