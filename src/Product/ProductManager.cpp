#include<iostream>
#include"Product.h"
#include "LinkedList.h"
#include "Utils.h"
#include <iomanip>
#include "ProductManager.h"
#include <cctype>

using namespace std;

ProductManager::ProductManager() {}
	Product* ProductManager::addproduct(string name, double price, int stock, string cat, string desc) {
		string id = "P" + to_string(nextProductNum++);
		Product product1(id, name, price, stock, cat, desc);
		product.insertTail(product1);
		return product.findById(id);
	}
	bool ProductManager::adjustProduct(string id, string name, double price, int stock, string cat, string desc) {
		Product* tempproduct = product.findById(id);
		if (tempproduct == nullptr) {
			return false;
		}
		tempproduct->setName(name);
		tempproduct->setPrice(price);
		tempproduct->setStock(stock);
		tempproduct->setCategory(cat);
		tempproduct->setDescription(desc);
		return true;
	}
	bool ProductManager::deleteProduct(string id) {
		return product.removeById(id);
	}
	Product* ProductManager::findProduct(string id) {
		return product.findById(id);
	}
	void ProductManager::displayAvailable() {
		Node<Product>* curr = product.getHead();
		cout << "\n===================================================================\n";
		cout << "| " << setw(33) << "In Stock Products" << setw(33) << "|\n";
		cout << "\n===================================================================\n";
		for (int i = 0;i < product.getSize();i++) {
			if (curr->data.getStock() > 0) {
				curr->data.displayProduct();
			}
			curr = curr->next;
		}
	}
	void ProductManager::lowStockReport(int threshold) {
		Node<Product>* curr = product.getHead();
		cout << "\n===================================================================\n";
		cout << "| " << setw(33) << "Low Stock Products" << setw(33) << "|\n";
		cout << "\n===================================================================\n";
		for (int i = 0;i < product.getSize();i++) {
			if (curr->data.getStock() < threshold) {
				curr->data.displayProduct();
			}
			curr = curr->next;
		}
	}
	void ProductManager::displayAll() {
		Node<Product>* curr = product.getHead();
		cout << "\n===================================================================\n";
		cout << "| " << setw(33) << "All Products" << setw(33) << "|\n";
		cout << "\n===================================================================\n";
		for (int i = 0;i < product.getSize();i++) {
			curr->data.displayProduct();
			curr = curr->next;
		}
	}
	void ProductManager::displayByCategory(string cat) {
		string searchCat = cat;
		for (int i = 0; i < searchCat.length(); i++) {
			searchCat[i] = tolower(static_cast<unsigned char>(searchCat[i]));
		}
		Node<Product>* curr = product.getHead();
		bool found = false;
		cout << "\n===================================================================\n";
		cout << "| " << setw(25) << cat << " category items" << setw(25) << " |\n";
		cout << "===================================================================\n";
		for (int i = 0; i < product.getSize(); i++) {
			string itemCat = curr->data.getCategory();
			for (int j = 0; j < itemCat.length(); j++) {
				itemCat[j] = tolower(static_cast<unsigned char>(itemCat[j]));
			}

			if (itemCat == searchCat) {
				curr->data.displayProduct();
				found = true;
			}
			curr = curr->next;
		}
		if (!found) {
			cout << "Category '" << cat << "' not found.\n";
		}
	}

	//Added by khaled
	
	// Adds a product loaded from the file (keeps its existing ID)
void ProductManager::addProduct(const Product& p) {
    product.insertTail(p);
}

// Gives FileManager read-only access to the list for saving
const LinkedList<Product>& ProductManager::getProducts() const {
    return product;
}

int ProductManager::getNextProductNum() const {
    return nextProductNum;
}

void ProductManager::setNextProductNum(int n) {
    nextProductNum = n;
}