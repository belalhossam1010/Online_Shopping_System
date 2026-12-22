#include "LinkedList.h"
#include <iostream>
#include<string>
#include"Product.h"

using namespace std;

	Product::Product() {}
	
	Product::Product(string id, string name, double price, int stock, string cat, string desc) {
		this->id = id;
		this->name = name;
		this->price = price;
		this->stock = stock;
		category = cat;
		description = desc;
	}

	//Setters
	void Product::setID(string id) { this->id = id; }
	void Product::setName(string name) { this->name = name; }
	void Product::setPrice(double price) { this->price = price; }
	void Product::setStock(int stock) { this->stock = stock; }
	void Product::setCategory(string cat) { this->category = cat; }
	void Product::setDescription(string desc) { this->description = desc; }
	//Getters
	string Product::getId() { return id; }
	string Product::getName() { return name; }
	double Product::getPrice() { return price; }
	int Product::getStock() { return stock; }
	string Product::getCategory() { return category; }
	string Product::getDescription() { return description; }


	bool Product::hasStock(int qty) {
		if (qty <= stock) {
			return true;
		}
		else {
			return false;
		}
	}

	bool Product::decreaseStock(int qty) {
		if (qty > stock) {
			return false;
		}
		else {
			stock = stock - qty;
			return true;
		}
	}
	void Product::increaseStock(int qty) {
		stock = stock + qty;
	}
	void Product::displayProduct() {
		cout << "------------------------------------------------------------------------\n";
		cout << "|                           Product Details                            |\n";
		cout << "------------------------------------------------------------------------\n";
		cout << "Product ID  : " << id << "\n";
		cout << "Name        : " << name << "\n";
		cout << "Price       : " << price << "\n";
		cout << "Category    : " << category << "\n";
		cout << "Description : " << description << "\n";
		cout << "------------------------------------------------------------------------\n";
	}
