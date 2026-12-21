#include<iostream>
#include "CartItem.h"
#include "LinkedList.h"
#include "Product.h"
#include <iomanip>
#include"Cart.h"
#include"ProductManager.h"

using namespace std;
	bool Cart::isEmpty() {
		return items.isEmpty();
	}
	void Cart::clearCart(ProductManager& pm) {
		Node<CartItem>* curr = items.getHead();
		while (curr != nullptr) {
			Product* p = pm.findProduct(curr->data.getProductId());
			if (p != nullptr) {
				p->increaseStock(curr->data.getQuantity());
			}
			curr = curr->next;
		}
		items.clear();
		cout << "Cart cleared successfully !";
	}
	bool Cart::addItem(Product*product,int qty) {
		if (items.findById(product->getId())!=nullptr) {//This item is already added to the cart before so you will update it 
			CartItem* cartitem = items.findById(product->getId());
			if (product->hasStock(qty)) {
				product->decreaseStock(qty);
				cartitem->setQuantity(cartitem->getQuantity() + qty);//updating the quantity in cart
				return true;
			}
			return false;
		}
		if (product->hasStock(qty)) {
			product->decreaseStock(qty);
			CartItem cartitem;
			cartitem.setProductId(product->getId());
			cartitem.setProductName(product->getName());
			cartitem.setUnitPrice(product->getPrice());
			cartitem.setQuantity(qty);
			items.insertTail(cartitem);
			return true;
		}
		return false;
	}
	void Cart::viewCart() {
		if (items.isEmpty()) {
			cout << "\n[ Your cart is empty. ]\n\n";
			return;
		}

		cout << "\n===================================================================\n";
		cout << left
			<< setw(10) << "ID"
			<< setw(22) << "Product Name"
			<< setw(12) << "Unit Price"
			<< setw(8) << "Qty"
			<< setw(12) << "Subtotal" << "\n";
		cout << "-------------------------------------------------------------------\n";

		cout << fixed << setprecision(2);
		Node<CartItem>* curr = items.getHead();
		while (curr != nullptr) {
			double subtotal = curr->data.getQuantity() * curr->data.getUnitPrice();
			cout << left
				<< setw(10) << curr->data.getProductId()
				<< setw(22) << curr->data.getProductName()
				<< "$" << setw(11) << curr->data.getUnitPrice()
				<< setw(8) << curr->data.getQuantity()
				<< "$" << subtotal << "\n";
			curr = curr->next;
		}

		cout << "-------------------------------------------------------------------\n";
		cout << right << setw(52) << "TOTAL: $" << calculateTotal() << "\n";
		cout << "===================================================================\n\n";
	}
	double Cart::calculateTotal() {
		if (items.isEmpty()) {
			return 0;
		}
		else {
			double total = 0;
			Node<CartItem>* curr = items.getHead();
			for (int i = 0;i < items.getSize();i++) {
				total = curr->data.getQuantity() * curr->data.getUnitPrice() + total;
				curr = curr->next;
			}
			return total;
		}

	}
	bool Cart::removeItem(string productId, ProductManager& pm) {
		CartItem* curr = items.findById(productId);
		if (curr == nullptr) {
			return false; // Item not in cart
		}

		Product* p = pm.findProduct(productId);
		if (p != nullptr) {
			p->increaseStock(curr->getQuantity());
		}

		return items.removeById(productId);
	}