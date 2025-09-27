// Ryan Ely 9/26/2025
// main.cpp

#include <iostream>
#include "list.h"
#include "tree.h"

int main() {
    // Linked List
    std::cout << "==== Testing Linked List ====" << std::endl;

    List myList(10.5); // start with one node
    myList.insert(1,20.5);
    myList.insert(2,30.5);
    myList.insert(1,15.0); // insert in middle
    myList.print();

    std::cout << "Length: " << myList.length() << std::endl;
    std::cout << "Element at index 2: " << myList.get(2) << std::endl;

    myList.remove(1);
    myList.print();

    myList.remove(0);
    myList.print();

    std::cout << "\n==== Testing AVL Tree ====" << std::endl;
    Tree avl;

    // Insert values
    const int numbers[20] = {50, 20, 70, 10, 30, 60, 80, 5, 15, 25, 35, 55, 65, 75, 85, 1, 12, 28, 38, 90};

    for (int i = 0; i < 20; i++) {
        avl.insert(numbers[i]);
    }

    std::cout << "The AVL Tree: ";
    avl.print();

    //Remove numbers
    avl.remove(5);
    avl.remove(70);

    std::cout << "After removing 5 and 70: ";
    avl.print();


    return 0;
}

