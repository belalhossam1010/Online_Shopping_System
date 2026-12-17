#include "LinkedList.h"
#include <iostream>

using namespace std;


class Product {
private:
	string id;
	string name;
	double price;
	int stock;
	string category;
	string description;

public:
	Product();
	
	Product(string id, string name, double price, int stock, string cat, string desc) {
		this->id = id;
		this->name = name;
		this->price = price;
		this->stock = stock;
		category = cat;
		description = desc;
	}

	//Setters
	void setID(string id) { this->ID = id; }
	void setName(string name) { this->Name = name; }
	void setPrice(double price) { this->price = price; }
	void setStock(int stock) { this->stock = stock; }
	void setCategory(string cat) { this->category = cat; }
	void setDescription(string desc) { this->description = desc; }
	//Getters
	string getID() { return ID; }
	string getName() { return Name; }
	double getPrice() { return price; }
	int getStock() { return stock; }
	string getCategory() { return category; }
	string getDescription() { return description; }


	bool hasStock(int qty) {
		if (qty <= stock) {
			return true
		}
		else {
			return false;
		}
	}

	bool decreaseStock(int qty) {
		if (qty > stock) {
			return false;
		}
		else {
			stock = stock - qty;
		}
	}
	void increaseStock(int qty) {
		stock = stock + qty;
	}
	void displayProduct() {
		cout << " -----------------------------------------------------------------------";
		cout << "|                                                                        |";
		cout << "      Product Details ";
		cout << "------------------------------------------------------------------------\n";
		cout << "Product ID :" << id << "\n";
		cout << "Name :" << name << "\n";
		cout << "Price :" << price<<"\n";
		cout << "Category :" << category << "\n";
		cout << "Description" << description << "\n";
	}

};