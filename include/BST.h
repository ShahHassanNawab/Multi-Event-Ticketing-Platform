
#ifndef BST_H
#define BST_H

#include "Booking.h"

#include <iostream>
#include <cstddef>

class BST {

private:

    struct Node {

        Booking data;
        Node* left;
        Node* right;

        Node(const Booking& booking)
            : data(booking),
              left(nullptr),
              right(nullptr) {}
    };

    Node* root;
    size_t currentSize;

    // Insert a booking recursively.
    Node* insertNode(
        Node* node,
        const Booking& booking,
        bool& inserted
    ) {

        if (node == nullptr) {

            inserted = true;
            return new Node(booking);
        }

        if (booking.bookingID < node->data.bookingID) {

            node->left = insertNode(
                node->left, booking, inserted
            );
        }

        else if (booking.bookingID > node->data.bookingID) {

            node->right = insertNode(
                node->right, booking, inserted
            );
        }

        // Duplicate Booking_ID is not allowed.
        return node;
    }

    // Find the smallest node in a subtree.
    Node* findMinimum(Node* node) const {

        while (node != nullptr && node->left != nullptr) {
            node = node->left;
        }

        return node;
    }

    // Delete a node recursively.
    Node* deleteNode(
        Node* node,
        int bookingID,
        bool& deleted
    ) {

        if (node == nullptr) {
            return nullptr;
        }

        if (bookingID < node->data.bookingID) {

            node->left = deleteNode(
                node->left, bookingID, deleted
            );
        }

        else if (bookingID > node->data.bookingID) {

            node->right = deleteNode(
                node->right, bookingID, deleted
            );
        }

        else {

            deleted = true;

            // Case 1: No left child.
            if (node->left == nullptr) {

                Node* temp = node->right;

                delete node;

                return temp;
            }

            // Case 2: No right child.
            if (node->right == nullptr) {

                Node* temp = node->left;

                delete node;

                return temp;
            }

            // Case 3: Two children.
            Node* successor = findMinimum(node->right);

            node->data = successor->data;

            bool successorDeleted = false;

            node->right = deleteNode(
                node->right,
                successor->data.bookingID,
                successorDeleted
            );
        }

        return node;
    }

    // Display records in ascending Booking_ID order.
    void inorder(
        Node* node,
        size_t limit,
        size_t& displayed
    ) const {

        if (node == nullptr || displayed >= limit) {
            return;
        }

        inorder(node->left, limit, displayed);

        if (displayed < limit) {

            node->data.display();
            displayed++;
        }

        inorder(node->right, limit, displayed);
    }

    // Free allocated memory.
    void destroy(Node* node) {

        if (node == nullptr) {
            return;
        }

        destroy(node->left);
        destroy(node->right);

        delete node;
    }

public:

    BST()
        : root(nullptr),
          currentSize(0) {}

    // Prevent shallow copying.
    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    ~BST() {
        clear();
    }

    // Insert a new booking.
    bool insert(const Booking& booking) {

        bool inserted = false;

        root = insertNode(root, booking, inserted);

        if (inserted) {
            currentSize++;
        }

        return inserted;
    }

    // Search by Booking ID.
    Booking* search(int bookingID) {

        Node* current = root;

        while (current != nullptr) {

            if (bookingID == current->data.bookingID) {
                return &current->data;
            }

            else if (bookingID < current->data.bookingID) {
                current = current->left;
            }

            else {
                current = current->right;
            }
        }

        return nullptr;
    }

    const Booking* search(int bookingID) const {

        const Node* current = root;

        while (current != nullptr) {

            if (bookingID == current->data.bookingID) {
                return &current->data;
            }

            else if (bookingID < current->data.bookingID) {
                current = current->left;
            }

            else {
                current = current->right;
            }
        }

        return nullptr;
    }

    // Delete a booking.
    bool remove(int bookingID) {

        bool deleted = false;

        root = deleteNode(root, bookingID, deleted);

        if (deleted) {
            currentSize--;
        }

        return deleted;
    }

    // Display bookings in sorted order.
    void display(size_t limit = 20) const {

        size_t displayed = 0;

        inorder(root, limit, displayed);

        std::cout << "\nDisplayed: "
                  << displayed
                  << " / "
                  << currentSize
                  << " bookings.\n";
    }

    size_t size() const {
        return currentSize;
    }

    bool isEmpty() const {
        return root == nullptr;
    }

    // Remove all nodes.
    void clear() {

        destroy(root);

        root = nullptr;
        currentSize = 0;
    }
};

#endif
