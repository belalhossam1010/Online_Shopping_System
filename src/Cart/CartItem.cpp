#include<iostream>

using namespace std;


class CartItem {
private:
	string productId;
	string productName;
	double unitPrice;
	int quantity;
public:
	CartItem();
	CartItem(string prodId, string name, double price, int qty) {
		productId = prodId;
		productName = name;
		unitPrice = price;
		quantity = qty;
	}
	// Setters
	void setProductId(string prodId) { this->productId = prodId; }
	void setProductName(string name) { this->productName = name; }
	void setUnitPrice(double price) { this->unitPrice = price; }
	void setQuantity(int qty) { this->quantity = qty; }

	// Getters
	string getProductId() { return productId; }
	string getProductName() { return productName; }
	double getUnitPrice() { return unitPrice; }
	int getQuantity() { return quantity; }


	double lineTotal() {
		return unitPrice * quantity;
	}

};