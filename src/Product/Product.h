#pragma once
#include <iostream>
#include <string>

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

    // Setters
    void setID(string id);
    void setName(string name);
    void setPrice(double price);
    void setStock(int stock);
    void setCategory(string cat);
    void setDescription(string desc);

    // Getters
    string getId();
    string getName();
    double getPrice();
    int getStock();
    string getCategory();
    string getDescription();

    bool hasStock(int qty);
    bool decreaseStock(int qty);
    void increaseStock(int qty);
    void displayProduct();
};