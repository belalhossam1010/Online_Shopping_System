#pragma once

#include <iostream>
#include <string>
using namespace std;

template <typename T>
class Node {
public:
    T data;
    Node<T>* next;

    Node(const T& val) : data(val), next(nullptr) {}
};

template <typename T>
class LinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    int size;

public:
   
    LinkedList() {
        head = nullptr;
        tail = nullptr;
        size = 0;
    }

    
    ~LinkedList() {
        clear();
    }

    LinkedList(const LinkedList<T>& other) {
    head = nullptr;
    tail = nullptr;
    size = 0;
    Node<T>* cur = other.head;
    while (cur != nullptr) {
        insertTail(cur->data);
        cur = cur->next;
    }
}

LinkedList<T>& operator=(const LinkedList<T>& other) {
    if (this == &other) {
        return *this;
    }
    clear();
    Node<T>* cur = other.head;
    while (cur != nullptr) {
        insertTail(cur->data);
        cur = cur->next;
    }
    return *this;
}


    
    void insertTail(const T& item) {
        Node<T>* newNode = new Node<T>(item);

        if (isEmpty()) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        size++;
    }

 
    bool removeById(const string& id) {
        if (isEmpty()) {
            return false;
        }

        Node<T>* current = head;
        Node<T>* previous = nullptr;

        while (current != nullptr) { 
            if (current->data.getId() == id) {
                if (previous == nullptr) {
                    
                    head = current->next;
                 if (head == nullptr) {
                        tail = nullptr;
                    }
                } else {
                    previous->next = current->next;
                    if (current == tail) {
                        tail = previous;
                    }
                }

                delete current;
                size--;
                return true;
            }

            previous = current;
            current = current->next;
        }

        return false;
    }

    
    T* findById(const string& id) {
        Node<T>* current = head;

        while (current != nullptr) {
            if (current->data.getId() == id) {
                return &(current->data);
            }
            current = current->next;
        }

        return nullptr;
    }

    T* findByEmail(const string& email) {
        Node<T>* current = head;

        while (current != nullptr) {
            if (current->data.getEmail() == email) {
                return &(current->data);
            }
            current = current->next;
        }

        return nullptr;
    }

    void clear(){
        Node<T>* current = head;

        while (current != nullptr) {
            Node<T>* nextNode = current->next;
            delete current;
            current = nextNode;
        }

        head = nullptr;
        tail = nullptr;
        size = 0;
    }

    
    bool isEmpty() const {
        return head == nullptr;
    }


    Node<T>* getHead() const {
        return head;
    }

    int getSize() const {
        return size;
    }
};

