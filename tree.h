//
// Created by elyry on 9/26/2025.
// tree.h

#ifndef HW2_TREE_H
#define HW2_TREE_H

#include <iostream>
using namespace std;

// Node struct
struct TreeNode {
    float data;
    TreeNode* left;
    TreeNode* right;
    int height;

    TreeNode(float value) : data(value), left(nullptr), right(nullptr), height(1) {}
};

// AVL Tree Class
class Tree {
public:
    TreeNode* root;

    Tree() : root (nullptr) {}

    // Get height of node
    int getHeight(const TreeNode* node) {
        if (node == nullptr) {
            return 0;
        } else {
        return node->height;
        }
    }

    // Get balance factor of a node
    int getBalance(const TreeNode* node) {
        if (node == nullptr) {
            return 0;
        }
        return getHeight(node->left) - getHeight(node->right);
    }

    // Right rotation
    TreeNode* rotateRight(TreeNode* y) {
        TreeNode* x = y->left;
        TreeNode* T2 = x->right;

        // Perform rotation
        x->right = y;
        y->left = T2;

        // Update heights
        y->height = 1 + max(getHeight(y->left), getHeight(y->right));
        x->height = 1 + max(getHeight(x->left), getHeight(x->right));

        return x; // new root
    }

    // Left rotation
    TreeNode* rotateLeft(TreeNode* x) {
        TreeNode* y = x->right;
        TreeNode* T2 = y->left;

        // Perform rotation
        y->left = x;
        x->right = T2;

        // Update heights
        x->height = 1 + max(getHeight(x->left), getHeight(x->right));
        y->height = 1 + max(getHeight(y->left), getHeight(y->right));

        return y;
    }

    // Insert node
    TreeNode* insert(TreeNode* node, float value) {
        if (node == nullptr) {
            return new TreeNode(value);
        }

        if (value < node->data) {
            node->left = insert(node->left, value);
        } else if (value > node->data) {
            node->right = insert(node->right, value);
        } else {
            return node;
        }

        // Update Height
        node->height = 1 + max(getHeight(node->left), getHeight(node->right));

        // Check Balance
        int balance = getBalance(node);

        // Left Left
        if (balance > 1 && value < node->left->data) {
            return rotateRight(node);
        }

        // Right Right
        if (balance < -1 && value > node->right->data) {
            return rotateLeft(node);
        }

        // Left Right
        if (balance > 1 && value > node->left->data) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }

        // Right Left
        if (balance < -1 && value < node->right->data) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
        }

        return node; // No rotation
    }


    void insert(float value) {
        root = insert(root, value);
    }

    // Get smallest node (used in deletion)
    TreeNode* minValueNode(TreeNode* node) {
        TreeNode* current = node;
        while (current->left != nullptr) {
            current = current->left;
        }
        return current;
    }

    // delete node
    TreeNode* remove(TreeNode* node, float value) {
        if (value < node->data) {
            node->left = remove(node->left, value);
        } else if (value > node->data) {
            node->right = remove(node->right, value);
        } else {
            // Node found
            if (node->left == nullptr || node->right == nullptr) {
                TreeNode* temp;
                if (node->left != nullptr) {
                    temp = node->left;
                } else {
                    temp = node->right;
                }

                if (temp == nullptr) {
                    temp = node;
                    node = nullptr;
                } else {
                    *node = *temp;
                }
                delete temp;
            } else {
                // Two children
                TreeNode* temp = minValueNode(node->right);
                node->data = temp->data;
                node->right = remove(node->right, temp->data);
            }
        }

        if (node == nullptr) {
            return node;
        }

        // Update height
        node->height = 1 + max(getHeight(node->left), getHeight(node->right));

        //Rebalance
        int balance = getBalance(node);

        if (balance > 1 && getBalance(node->left) >= 0) {
            return rotateRight(node);
        }

        if (balance > 1 && getBalance(node->left) < 0) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }

        if (balance < -1 && getBalance(node->right) <= 0) {
            return rotateLeft(node);
        }

        if (balance < -1 && getBalance(node->right) > 0) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    void remove(float value) {
        root = remove(root, value);
    }

    // In-Order print
    static void printInOrder(TreeNode* node) {
        if (node == nullptr) {
            return;
        }
        printInOrder(node->left);
        cout << node->data << " ";
        printInOrder(node->right);
    }

    void print() const {
        printInOrder(root);
        cout << endl;
    }
};

#endif //HW2_TREE_H