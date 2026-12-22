
#ifndef ARRAY_H
#define ARRAY_H

#include "Booking.h"

#include <iostream>
#include <algorithm>
#include <stdexcept>

class DynamicArray {

private:

    Booking* data;

    size_t currentSize;
    size_t capacity;

    // Increase capacity when the array becomes full.
    void resize() {

        size_t newCapacity =
            (capacity == 0) ? 2 : capacity * 2;

        Booking* newData = new Booking[newCapacity];

        for (size_t i = 0; i < currentSize; i++) {
            newData[i] = data[i];
        }

        delete[] data;

        data = newData;
        capacity = newCapacity;
    }

public:

    DynamicArray(size_t initialCapacity = 2)
        : data(nullptr),
          currentSize(0),
          capacity(initialCapacity) {

        if (capacity == 0) {
            capacity = 2;
        }

        data = new Booking[capacity];
    }

    // Prevent shallow copying.
    DynamicArray(const DynamicArray&) = delete;
    DynamicArray& operator=(const DynamicArray&) = delete;

    ~DynamicArray() {
        delete[] data;
    }

    // Add a record at the end.
    void append(const Booking& booking) {

        if (currentSize == capacity) {
            resize();
        }

        data[currentSize] = booking;
        currentSize++;
    }

    // Insert while checking duplicate Booking IDs.
    bool insert(const Booking& booking) {

        if (search(booking.bookingID) != nullptr) {
            return false;
        }

        append(booking);

        return true;
    }

    // Search by Booking ID.
    Booking* search(int bookingID) {

        for (size_t i = 0; i < currentSize; i++) {

            if (data[i].bookingID == bookingID) {
                return &data[i];
            }
        }

        return nullptr;
    }

    const Booking* search(int bookingID) const {

        for (size_t i = 0; i < currentSize; i++) {

            if (data[i].bookingID == bookingID) {
                return &data[i];
            }
        }

        return nullptr;
    }

    // Delete a booking and shift remaining records.
    bool remove(int bookingID) {

        for (size_t i = 0; i < currentSize; i++) {

            if (data[i].bookingID == bookingID) {

                for (size_t j = i; j + 1 < currentSize; j++) {
                    data[j] = data[j + 1];
                }

                currentSize--;

                return true;
            }
        }

        return false;
    }

    // Display records.
    void display(size_t limit = 20) const {

        size_t count = std::min(currentSize, limit);

        for (size_t i = 0; i < count; i++) {
            data[i].display();
        }

        std::cout << "\nDisplayed: " << count
                  << " / " << currentSize << " bookings.\n";
    }

    size_t size() const {
        return currentSize;
    }

    size_t getCapacity() const {
        return capacity;
    }

    bool isEmpty() const {
        return currentSize == 0;
    }

    void clear() {
        currentSize = 0;
    }
};

#endif
