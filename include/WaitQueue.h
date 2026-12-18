
#ifndef WAITQUEUE_H
#define WAITQUEUE_H

#include <iostream>

// Information about one waiting request
struct WaitRequest {

    int requestID;
    int customerID;
    int eventID;

    // Default constructor
    WaitRequest() {
        requestID = 0;
        customerID = 0;
        eventID = 0;
    }

    // Parameterized constructor
    WaitRequest(int rID, int cID, int eID) {
        requestID = rID;
        customerID = cID;
        eventID = eID;
    }
};


class WaitQueue {

private:

    WaitRequest* arr;

    int front;
    int rear;
    int count;
    int capacity;


    // Increase queue capacity
    void resize() {

        int newCapacity = capacity * 2;

        WaitRequest* newArr =
            new WaitRequest[newCapacity];

        // Copy elements in correct FIFO order
        for (int i = 0; i < count; i++) {

            newArr[i] =
                arr[(front + i) % capacity];
        }

        delete[] arr;

        arr = newArr;

        capacity = newCapacity;
        front = 0;
        rear = count - 1;
    }


public:

    // Constructor
    WaitQueue(int initialCapacity = 10) {

        if (initialCapacity <= 0)
            initialCapacity = 10;

        capacity = initialCapacity;

        arr = new WaitRequest[capacity];

        front = 0;
        rear = -1;
        count = 0;
    }


    // Prevent shallow copying
    WaitQueue(const WaitQueue&) = delete;

    WaitQueue& operator=(const WaitQueue&) = delete;


    // Destructor
    ~WaitQueue() {

        delete[] arr;
    }


    // Check whether queue is empty
    bool isEmpty() const {

        return count == 0;
    }


    // Return number of waiting customers
    int getSize() const {

        return count;
    }


    // Add customer at rear
    bool enqueue(const WaitRequest& request) {

        if (count == capacity) {

            resize();
        }

        rear = (rear + 1) % capacity;

        arr[rear] = request;

        count++;

        return true;
    }


    // Remove customer from front
    bool dequeue(WaitRequest& request) {

        if (isEmpty()) {

            std::cout << "\nWaitlist is empty!\n";

            return false;
        }

        request = arr[front];

        front = (front + 1) % capacity;

        count--;

        if (count == 0) {

            front = 0;
            rear = -1;
        }

        return true;
    }


    // View first waiting customer without removing
    bool peek(WaitRequest& request) const {

        if (isEmpty()) {

            return false;
        }

        request = arr[front];

        return true;
    }


    // Remove a specific request using request ID
    bool removeRequest(int requestID) {

        int position = -1;

        // Search for request
        for (int i = 0; i < count; i++) {

            int index = (front + i) % capacity;

            if (arr[index].requestID == requestID) {

                position = i;
                break;
            }
        }

        if (position == -1) {

            return false;
        }

        // Shift following elements toward front
        for (int i = position; i < count - 1; i++) {

            int current = (front + i) % capacity;

            int next = (front + i + 1) % capacity;

            arr[current] = arr[next];
        }

        rear = (rear - 1 + capacity) % capacity;

        count--;

        if (count == 0) {

            front = 0;
            rear = -1;
        }

        return true;
    }


    // Remove a request belonging to a specific customer
    bool removeRequest(int requestID, int customerID) {

        int position = -1;

        // Search using both IDs
        for (int i = 0; i < count; i++) {

            int index = (front + i) % capacity;

            if (arr[index].requestID == requestID &&
                arr[index].customerID == customerID) {

                position = i;
                break;
            }
        }

        if (position == -1) {

            return false;
        }

        // Shift following elements toward front
        for (int i = position; i < count - 1; i++) {

            int current = (front + i) % capacity;

            int next = (front + i + 1) % capacity;

            arr[current] = arr[next];
        }

        rear = (rear - 1 + capacity) % capacity;

        count--;

        if (count == 0) {

            front = 0;
            rear = -1;
        }

        return true;
    }


    // Move constructor
    WaitQueue(WaitQueue&& other) noexcept {

        arr = other.arr;

        front = other.front;
        rear = other.rear;
        count = other.count;
        capacity = other.capacity;

        // Leave old queue empty and safe to destroy
        other.arr = nullptr;

        other.front = 0;
        other.rear = -1;
        other.count = 0;
        other.capacity = 0;
    }


    // Move assignment operator
    WaitQueue& operator=(WaitQueue&& other) noexcept {

        if (this != &other) {

            delete[] arr;

            arr = other.arr;

            front = other.front;
            rear = other.rear;
            count = other.count;
            capacity = other.capacity;

            other.arr = nullptr;

            other.front = 0;
            other.rear = -1;
            other.count = 0;
            other.capacity = 0;
        }

        return *this;
    }


    // Display waiting list
    void display() const {

        if (isEmpty()) {

            std::cout << "\nNo customers in waiting list.\n";

            return;
        }

        std::cout << "\n===== WAITING LIST =====\n";

        for (int i = 0; i < count; i++) {

            int index = (front + i) % capacity;

            std::cout << "\nRequest ID: "
                      << arr[index].requestID;

            std::cout << "\nCustomer ID: "
                      << arr[index].customerID;

            std::cout << "\nEvent ID: "
                      << arr[index].eventID;

            std::cout << "\n----------------------\n";
        }
    }

};

#endif
