
#ifndef CUSTOMERBST_H
#define CUSTOMERBST_H

#include <iostream>
#include <string>
using namespace std;

// Customer information
struct Customer {
    int customerID;
    string name;
    string email;

    Customer() {
        customerID = 0;
    }

    Customer(int id, string n, string e) {
        customerID = id;
        name = n;
        email = e;
    }
};

class CustomerBST {

private:

    // Node of Binary Search Tree
    struct Node {
        Customer data;
        Node* left;
        Node* right;

        Node(Customer customer) {
            data = customer;
            left = nullptr;
            right = nullptr;
        }
    };

    Node* root;

    // Insert a customer recursively
    bool insertNode(Node*& current, const Customer& customer) {

        if (current == nullptr) {
            current = new Node(customer);
            return true;
        }

        if (customer.customerID < current->data.customerID) {
            return insertNode(current->left, customer);
        }

        else if (customer.customerID > current->data.customerID) {
            return insertNode(current->right, customer);
        }

        // Duplicate customer ID is not allowed
        return false;
    }

    // Search for a customer recursively
    Node* searchNode(Node* current, int id) {

        if (current == nullptr || current->data.customerID == id)
            return current;

        if (id < current->data.customerID)
            return searchNode(current->left, id);

        return searchNode(current->right, id);
    }

    // Find the smallest node in a subtree
    Node* findMin(Node* current) {

        while (current != nullptr && current->left != nullptr) {
            current = current->left;
        }

        return current;
    }

    // Delete a customer recursively
    bool deleteNode(Node*& current, int id) {

        if (current == nullptr)
            return false;

        if (id < current->data.customerID) {
            return deleteNode(current->left, id);
        }

        else if (id > current->data.customerID) {
            return deleteNode(current->right, id);
        }

        else {

            // Case 1: No child
            if (current->left == nullptr &&
                current->right == nullptr) {

                delete current;
                current = nullptr;
            }

            // Case 2: Only right child
            else if (current->left == nullptr) {

                Node* temp = current;
                current = current->right;
                delete temp;
            }

            // Case 2: Only left child
            else if (current->right == nullptr) {

                Node* temp = current;
                current = current->left;
                delete temp;
            }

            // Case 3: Two children
            else {

                Node* successor = findMin(current->right);

                current->data = successor->data;

                deleteNode(current->right,
                           successor->data.customerID);
            }

            return true;
        }
    }

    // Inorder traversal
    void inorder(Node* current) {

        if (current == nullptr)
            return;

        inorder(current->left);

        cout << "\nCustomer ID: "
             << current->data.customerID;

        cout << "\nName: " << current->data.name;
        cout << "\nEmail: " << current->data.email;
        cout << "\n----------------------\n";

        inorder(current->right);
    }

    // Display customers within a given ID range
    void rangeQueryNode(Node* current, int low, int high) {

        if (current == nullptr)
            return;

        if (current->data.customerID > low)
            rangeQueryNode(current->left, low, high);

        if (current->data.customerID >= low &&
            current->data.customerID <= high) {

            cout << "\nID: " << current->data.customerID;
            cout << "\nName: " << current->data.name;
            cout << "\nEmail: " << current->data.email;
            cout << "\n----------------------\n";
        }

        if (current->data.customerID < high)
            rangeQueryNode(current->right, low, high);
    }

    // Release all dynamically allocated nodes
    void destroyTree(Node* current) {

        if (current == nullptr)
            return;

        destroyTree(current->left);
        destroyTree(current->right);

        delete current;
    }

public:

    // Constructor
    CustomerBST() {
        root = nullptr;
    }

    // Prevent accidental shallow copying of the tree
    CustomerBST(const CustomerBST&) = delete;
    CustomerBST& operator=(const CustomerBST&) = delete;

    // Destructor
    ~CustomerBST() {
        destroyTree(root);
    }

    // Public insert function
    bool insertCustomer(int id, string name, string email) {

        Customer customer(id, name, email);

        return insertNode(root, customer);
    }

    // Public search function
    Customer* searchCustomer(int id) {

        Node* result = searchNode(root, id);

        if (result == nullptr)
            return nullptr;

        return &(result->data);
    }

    // Public delete function
    bool deleteCustomer(int id) {

        return deleteNode(root, id);
    }

    // Display all customers
    void displayCustomers() {

        if (root == nullptr) {
            cout << "\nNo customers registered.\n";
            return;
        }

        cout << "\n===== CUSTOMER RECORDS =====\n";

        inorder(root);
    }

    // Range query
    void rangeQuery(int low, int high) {

        if (low > high) {
            cout << "\nInvalid range.\n";
            return;
        }

        cout << "\n===== CUSTOMERS IN RANGE =====\n";

        rangeQueryNode(root, low, high);
    }
};

#endif
