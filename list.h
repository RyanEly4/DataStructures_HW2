//
// Created by elyry on 9/26/2025.
// list.h

#ifndef HW2_LIST_H
#define HW2_LIST_H

#include <iostream>

// Node structure
struct Node {
    float data;  // payload
    Node* next;  // pointer to the next node

    // Constructor
    Node(float v) : data(v), next(nullptr) {}
};

class List {
public:
    Node* head;  // pointer to head node

    // Constructors
    List (float value) {
        head = new Node(value);
    }

    // Destructor
    ~List() {
        Node* current = head;
        while (current) {
            Node* next = current->next;
            delete current;
            current = next;
        }
    }

    // Print elements
    void print() {
        Node* current = head;
        std::cout << "This is the list: ";
        while (current) {
            std::cout << current->data << " ";
            current = current->next;
        }
        std::cout << std::endl;
    }

    // Get length of list
    int length() {
        int count = 0;
        Node* current = head;
        while (current) {
            count++;
            current = current->next;
        }
        return count;
    }

    // Get value at index
    float get(int index) {
        Node* current = head;
        int i = 0;
        while (current && i < index) {
            current = current->next;
            i++;
        }
        if (current == nullptr) {
            std::cout << "Index out of range!" << std::endl;
            return -1;
        }
        return current->data;
    }

    // Insert value at index
    void insert(int index, float value) {
        if (index == 0) {
            Node* newNode = new Node(value);
            newNode->next = head;
            head = newNode;
            return;
        }

        Node* current = head;
        int i = 0;
        while (current && i < index - 1) {
            current = current->next;
            i++;
        }

        if (current == nullptr) {
            std::cout << "Index out of range" << std::endl;
            return;
        }

        Node* newNode = new Node(value);
        newNode->next = current->next;
        current->next = newNode;
    }

    // Remove node at index
    void remove(int index) {
        if (head == nullptr) {
            std::cout << "List is empty!" << std::endl;
            return;
        }

        if (index == 0) {
            Node* temp = head;
            head = head->next;
            delete temp;
            return;
        }

        Node* current = head;
        int i = 0;
        while (current->next && i < index - 1) {
            current = current->next;
            i++;
        }

        if (current->next == nullptr) {
            std::cout << "Index out of range!!" << std::endl;
            return;
        }

        Node* temp = current->next;
        current->next = temp->next;
        delete temp;
    }
};

#endif //HW2_LIST_H
