
#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include "Booking.h"

#include <iostream>
#include <algorithm>

class LinkedList {

private:

    struct Node {

        Booking data;
        Node* next;

        Node(const Booking& booking)
            : data(booking), next(nullptr) {}
    };

    Node* head;
    Node* tail;

    size_t currentSize;

public:

    LinkedList()
        : head(nullptr),
          tail(nullptr),
          currentSize(0) {}

    // Prevent shallow copying.
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    // Release all allocated nodes.
    ~LinkedList() {
        clear();
    }

    // Add a booking at the end.
    void append(const Booking& booking) {

        Node* newNode = new Node(booking);

        if (head == nullptr) {

            head = newNode;
            tail = newNode;
        }

        else {

            tail->next = newNode;
            tail = newNode;
        }

        currentSize++;
    }

    // Insert while checking duplicate IDs.
    bool insert(const Booking& booking) {

        if (search(booking.bookingID) != nullptr) {
            return false;
        }

        append(booking);

        return true;
    }

    // Search by Booking ID.
    Booking* search(int bookingID) {

        Node* current = head;

        while (current != nullptr) {

            if (current->data.bookingID == bookingID) {
                return &current->data;
            }

            current = current->next;
        }

        return nullptr;
    }

    const Booking* search(int bookingID) const {

        const Node* current = head;

        while (current != nullptr) {

            if (current->data.bookingID == bookingID) {
                return &current->data;
            }

            current = current->next;
        }

        return nullptr;
    }

    // Delete a booking by ID.
    bool remove(int bookingID) {

        Node* current = head;
        Node* previous = nullptr;

        while (current != nullptr) {

            if (current->data.bookingID == bookingID) {

                if (previous == nullptr) {
                    head = current->next;
                }

                else {
                    previous->next = current->next;
                }

                if (current == tail) {
                    tail = previous;
                }

                delete current;

                currentSize--;

                if (head == nullptr) {
                    tail = nullptr;
                }

                return true;
            }

            previous = current;
            current = current->next;
        }

        return false;
    }

    // Display records.
    void display(size_t limit = 20) const {

        const Node* current = head;

        size_t count = 0;

        while (current != nullptr && count < limit) {

            current->data.display();

            current = current->next;
            count++;
        }

        std::cout << "\nDisplayed: " << count
                  << " / " << currentSize << " bookings.\n";
    }

    size_t size() const {
        return currentSize;
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    // Delete all nodes.
    void clear() {

        Node* current = head;

        while (current != nullptr) {

            Node* nextNode = current->next;

            delete current;

            current = nextNode;
        }

        head = nullptr;
        tail = nullptr;

        currentSize = 0;
    }
};

#endif
