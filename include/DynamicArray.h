
#ifndef DYNAMICARRAY_H
#define DYNAMICARRAY_H

#include <iostream>
#include <utility>
using namespace std;

template <typename T>
class DynamicArray {

private:

    T* arr;

    int size;
    int capacity;

    // Increase array capacity
    void resize() {

        int newCapacity = capacity * 2;

        T* newArr = new T[newCapacity];

        // Move existing elements into new array
        for (int i = 0; i < size; i++) {

            newArr[i] = std::move(arr[i]);
        }

        delete[] arr;

        arr = newArr;

        capacity = newCapacity;
    }

public:

    // Constructor
    DynamicArray(int initialCapacity = 10) {

        if (initialCapacity <= 0)
            initialCapacity = 10;

        capacity = initialCapacity;

        size = 0;

        arr = new T[capacity];
    }

    // Prevent accidental shallow copying
    DynamicArray(const DynamicArray&) = delete;

    DynamicArray& operator=(const DynamicArray&) = delete;

    // Destructor
    ~DynamicArray() {

        delete[] arr;
    }

    // Return current number of elements
    int getSize() const {

        return size;
    }

    // Return current capacity
    int getCapacity() const {

        return capacity;
    }

    // Check whether array is empty
    bool isEmpty() const {

        return size == 0;
    }

    // Add a copied element
    void pushBack(const T& value) {

        if (size == capacity) {
            resize();
        }

        arr[size] = value;

        size++;
    }

    // Add a moved element
    void pushBack(T&& value) {

        if (size == capacity) {
            resize();
        }

        arr[size] = std::move(value);

        size++;
    }

    // Access an element
    T& get(int index) {

        if (index < 0 || index >= size) {
            throw out_of_range("Invalid array index");
        }

        return arr[index];
    }

    // Read-only element access
    const T& get(int index) const {

        if (index < 0 || index >= size) {
            throw out_of_range("Invalid array index");
        }

        return arr[index];
    }

    // Access using [] operator
    T& operator[](int index) {

        return get(index);
    }

    const T& operator[](int index) const {

        return get(index);
    }

    // Remove an element at a given index
    bool removeAt(int index) {

        if (index < 0 || index >= size) {
            return false;
        }

        // Shift elements toward the left
        for (int i = index; i < size - 1; i++) {

            arr[i] = std::move(arr[i + 1]);
        }

        size--;

        return true;
    }

    // Remove all elements
    void clear() {

        size = 0;
    }

    // Display array elements
    void display() const {

        if (isEmpty()) {

            cout << "\nArray is empty.\n";

            return;
        }

        for (int i = 0; i < size; i++) {

            cout << "Element " << i + 1 << "\n";
        }
    }
};

#endif
