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

	Product(string id, string name, double price, int stock, string cat, string desc);

	//Setters
	void setID(string id);
	void setName(string name);
	void setPrice(double price);
	void setStock(int stock);
	void setCategory(string cat);
	void setDescription(string desc);
	//Getters
	string getID() { return ID; }
	string getName() { return Name; }
	double getPrice() { return price; }
	int getStock() { return stock; }
	string getCategory() { return category; }
	string getDescription() { return description; }


	bool hasStock(int qty);
	bool decreaseStock(int qty);
	void increaseStock(int qty);
	void displayProduct();

};