
#ifndef BENCHMARKLAB_H
#define BENCHMARKLAB_H

#include <iostream>
#include <chrono>
#include <iomanip>

using namespace std;
using namespace chrono;

class BenchmarkLab {

private:

    // BST node used only for benchmarking
    struct Node {

        int key;

        Node* left;
        Node* right;

        Node(int value) {

            key = value;
            left = nullptr;
            right = nullptr;
        }
    };

    Node* root;

    // Insert into benchmark BST
    void insertBST(Node*& current, int value) {

        if (current == nullptr) {

            current = new Node(value);
            return;
        }

        if (value < current->key) {

            insertBST(current->left, value);
        }
        else if (value > current->key) {

            insertBST(current->right, value);
        }
    }

    // Search in benchmark BST
    bool searchBST(Node* current, int value) const {

        while (current != nullptr) {

            if (current->key == value)
                return true;

            if (value < current->key)
                current = current->left;

            else
                current = current->right;
        }

        return false;
    }

    // Destroy benchmark BST
    void destroyTree(Node* current) {

        if (current == nullptr)
            return;

        destroyTree(current->left);
        destroyTree(current->right);

        delete current;
    }

    // Generate reproducible, distinct keys
    int generateKey(int index, int n) const {

        return static_cast<int>(
            (static_cast<long long>(index) * 7919) % n
        ) + 1;
    }

    // Run one benchmark
    void runTest(int n) {

        cout << "\n====================================\n";
        cout << "DATASET SIZE: " << n << " RECORDS\n";
        cout << "====================================\n";

        // Create a fresh BST
        root = nullptr;

        // Array for linear search
        int* arr = new int[n];

        // =================================
        // BST INSERTION
        // =================================

        auto start = high_resolution_clock::now();

        for (int i = 0; i < n; i++) {

            int value = generateKey(i, n);

            insertBST(root, value);
        }

        auto end = high_resolution_clock::now();

        double bstInsertTime =
            duration<double, milli>(end - start).count();

        // =================================
        // DYNAMIC ARRAY INSERTION
        // =================================

        int capacity = 10;
        int size = 0;

        int* dynamicArr = new int[capacity];

        start = high_resolution_clock::now();

        for (int i = 0; i < n; i++) {

            if (size == capacity) {

                int newCapacity = capacity * 2;

                int* newArr = new int[newCapacity];

                for (int j = 0; j < size; j++) {
                    newArr[j] = dynamicArr[j];
                }

                delete[] dynamicArr;

                dynamicArr = newArr;

                capacity = newCapacity;
            }

            dynamicArr[size] = generateKey(i, n);

            size++;
        }

        end = high_resolution_clock::now();

        double arrayInsertTime =
            duration<double, milli>(end - start).count();

        // =================================
        // LINEAR SEARCH
        // =================================

        const int SEARCHES = 1000;

        int foundLinear = 0;

        start = high_resolution_clock::now();

        for (int i = 0; i < SEARCHES; i++) {

            int target = generateKey(i, n);

            for (int j = 0; j < n; j++) {

                if (arr[j] == target) {

                    foundLinear++;
                    break;
                }
            }
        }

        end = high_resolution_clock::now();

        double linearSearchTime =
            duration<double, milli>(end - start).count();

        // =================================
        // BST SEARCH
        // =================================

        int foundBST = 0;

        start = high_resolution_clock::now();

        for (int i = 0; i < SEARCHES; i++) {

            int target = generateKey(i, n);

            if (searchBST(root, target)) {
                foundBST++;
            }
        }

        end = high_resolution_clock::now();

        double bstSearchTime =
            duration<double, milli>(end - start).count();

        // =================================
        // DISPLAY RESULTS
        // =================================

        cout << fixed << setprecision(4);

        cout << "\nINSERTION COMPARISON\n";

        cout << "BST Insertion: "
             << bstInsertTime << " ms\n";

        cout << "Dynamic Array Insertion: "
             << arrayInsertTime << " ms\n";

        cout << "\nSEARCH COMPARISON (1000 searches)\n";

        cout << "Linear Search: "
             << linearSearchTime << " ms\n";

        cout << "BST Search: "
             << bstSearchTime << " ms\n";

        cout << "\nSuccessful Linear Searches: "
             << foundLinear << "\n";

        cout << "Successful BST Searches: "
             << foundBST << "\n";

        // Release memory
        destroyTree(root);
        root = nullptr;

        delete[] arr;
        delete[] dynamicArr;
    }

public:

    BenchmarkLab() {

        root = nullptr;
    }

    // Prevent copying
    BenchmarkLab(const BenchmarkLab&) = delete;

    BenchmarkLab& operator=(const BenchmarkLab&) = delete;

    ~BenchmarkLab() {

        destroyTree(root);
    }

    // Run all dataset tests
    void runAll() {

        cout << "\n";
        cout << "====================================\n";
        cout << "       BENCHMARK LAB\n";
        cout << "====================================\n";

        int sizes[] = {
            10000,
            25000,
            50000,
            75000
        };

        for (int i = 0; i < 4; i++) {

            runTest(sizes[i]);
        }

        cout << "\n====================================\n";
        cout << "       BENCHMARK COMPLETED\n";
        cout << "====================================\n";
    }
};

#endif
