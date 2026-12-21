#pragma once
#include <string>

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
	CartItem(string prodId, string name, double price, int qty);
	// Setters
	void setProductId(string prodId);
	void setProductName(string name);
	void setUnitPrice(double price);
	void setQuantity(int qty);

	// Getters
	string getProductId();
	string getProductName();
	double getUnitPrice();
	int getQuantity();
	string getId();


	double lineTotal();

};