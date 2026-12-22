
#ifndef AVL_H
#define AVL_H

#include "Booking.h"

#include <iostream>
#include <algorithm>
#include <cstddef>

class AVL {

private:

    struct Node {

        Booking data;
        Node* left;
        Node* right;
        int height;

        Node(const Booking& booking)
            : data(booking),
              left(nullptr),
              right(nullptr),
              height(1) {}
    };

    Node* root;
    size_t currentSize;

    // Return height of a node.
    int getHeight(Node* node) const {

        if (node == nullptr) {
            return 0;
        }

        return node->height;
    }

    // Calculate balance factor.
    int getBalance(Node* node) const {

        if (node == nullptr) {
            return 0;
        }

        return getHeight(node->left)
             - getHeight(node->right);
    }

    // Update node height.
    void updateHeight(Node* node) {

        node->height = 1 + std::max(
            getHeight(node->left),
            getHeight(node->right)
        );
    }

    // Right rotation.
    Node* rotateRight(Node* y) {

        Node* x = y->left;
        Node* T2 = x->right;

        x->right = y;
        y->left = T2;

        updateHeight(y);
        updateHeight(x);

        return x;
    }

    // Left rotation.
    Node* rotateLeft(Node* x) {

        Node* y = x->right;
        Node* T2 = y->left;

        y->left = x;
        x->right = T2;

        updateHeight(x);
        updateHeight(y);

        return y;
    }

    // Balance a node when necessary.
    Node* balanceNode(Node* node) {

        if (node == nullptr) {
            return nullptr;
        }

        updateHeight(node);

        int balance = getBalance(node);

        // Left Left case.
        if (balance > 1 &&
            getBalance(node->left) >= 0) {

            return rotateRight(node);
        }

        // Right Right case.
        if (balance < -1 &&
            getBalance(node->right) <= 0) {

            return rotateLeft(node);
        }

        // Left Right case.
        if (balance > 1 &&
            getBalance(node->left) < 0) {

            node->left = rotateLeft(node->left);

            return rotateRight(node);
        }

        // Right Left case.
        if (balance < -1 &&
            getBalance(node->right) > 0) {

            node->right = rotateRight(node->right);

            return rotateLeft(node);
        }

        return node;
    }

    // Recursive insertion.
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

        else {

            // Duplicate Booking_ID is not allowed.
            return node;
        }

        if (!inserted) {
            return node;
        }

        return balanceNode(node);
    }

    // Find smallest node in a subtree.
    Node* findMinimum(Node* node) const {

        while (node->left != nullptr) {
            node = node->left;
        }

        return node;
    }

    // Recursive deletion.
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

            // Case 1 and 2: Zero or one child.
            if (node->left == nullptr ||
                node->right == nullptr) {

                Node* child = (node->left != nullptr)
                    ? node->left
                    : node->right;

                delete node;

                return child;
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

        return balanceNode(node);
    }

    // Inorder traversal.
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

    // Release allocated memory.
    void destroy(Node* node) {

        if (node == nullptr) {
            return;
        }

        destroy(node->left);
        destroy(node->right);

        delete node;
    }

public:

    AVL()
        : root(nullptr),
          currentSize(0) {}

    // Prevent shallow copying.
    AVL(const AVL&) = delete;
    AVL& operator=(const AVL&) = delete;

    ~AVL() {
        clear();
    }

    // Insert booking.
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

    // Delete booking.
    bool remove(int bookingID) {

        bool deleted = false;

        root = deleteNode(root, bookingID, deleted);

        if (deleted) {
            currentSize--;
        }

        return deleted;
    }

    // Display records in ascending order.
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

    // Get overall tree height.
    int getTreeHeight() const {
        return getHeight(root);
    }

    // Remove all nodes.
    void clear() {

        destroy(root);

        root = nullptr;
        currentSize = 0;
    }
};

#endif
