#pragma once
#include <string>
using namespace std;

class ReturnRecord {
private:
    string returnId;
    string orderId;
    string customerId;
    string productId;
    int quantity;
    string returnDate;
    double refundValue;

public:
    ReturnRecord();
    ReturnRecord(string retId, string ordId, string custId, string prodId,
                 int qty, string date, double refund);

    // Setters
    void setReturnId(string retId);
    void setOrderId(string ordId);
    void setCustomerId(string custId);
    void setProductId(string prodId);
    void setQuantity(int qty);
    void setReturnDate(string date);
    void setRefundValue(double refund);

    // Getters
    string getReturnId() const;
    string getid() const;
    string getOrderId() const;
    string getCustomerId() const;
    string getProductId() const;
    int getQuantity() const;
    string getReturnDate() const;
    double getRefundValue() const;

    void display();
};
