
#ifndef UNDOSTACK_H
#define UNDOSTACK_H

#include <iostream>
#include "Booking.h"
using namespace std;

class UndoStack {

private:

    UndoRecord* arr;

    int top;
    int capacity;

    // Increase stack capacity when it becomes full
    void resize() {

        int newCapacity = capacity * 2;

        UndoRecord* newArr = new UndoRecord[newCapacity];

        // Copy existing stack records
        for (int i = 0; i <= top; i++) {
            newArr[i] = arr[i];
        }

        delete[] arr;

        arr = newArr;
        capacity = newCapacity;
    }

public:

    // Constructor
    UndoStack(int initialCapacity = 10) {

        if (initialCapacity <= 0)
            initialCapacity = 10;

        capacity = initialCapacity;

        arr = new UndoRecord[capacity];

        top = -1;
    }

    // Prevent accidental shallow copying
    UndoStack(const UndoStack&) = delete;
    UndoStack& operator=(const UndoStack&) = delete;

    // Destructor
    ~UndoStack() {

        delete[] arr;
    }

    // Check whether stack is empty
    bool isEmpty() const {

        return top == -1;
    }

    // Return the number of records
    int getSize() const {

        return top + 1;
    }

    // Push a cancelled booking into the stack
    bool push(const UndoRecord& record) {

        if (top + 1 == capacity) {
            resize();
        }

        top++;

        arr[top] = record;

        return true;
    }

    // Pop the most recent cancellation
    bool pop(UndoRecord& record) {

        if (isEmpty()) {

            cout << "\nNothing to undo!\n";

            return false;
        }

        record = arr[top];

        top--;

        return true;
    }

    // View the latest cancellation without removing it
    bool peek(UndoRecord& record) const {

        if (isEmpty())
            return false;

        record = arr[top];

        return true;
    }

    // Display all undo records
    void display() const {

        if (isEmpty()) {

            cout << "\nUndo history is empty.\n";

            return;
        }

        cout << "\n===== UNDO HISTORY =====\n";

        for (int i = top; i >= 0; i--) {

            cout << "\nCancelled Ticket ID: "
                 << arr[i].cancelledBooking.ticketID;

            cout << "\nCustomer ID: "
                 << arr[i].cancelledBooking.customerID;

            cout << "\nEvent ID: "
                 << arr[i].cancelledBooking.eventID;

            cout << "\nSeat Number: "
                 << arr[i].cancelledBooking.seatNumber;

            cout << "\n----------------------\n";
        }
    }
};

#endif
