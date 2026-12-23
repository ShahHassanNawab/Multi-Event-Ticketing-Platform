
#include "Booking.h"
#include "DatasetLoader.h"
#include "Array.h"
#include "LinkedList.h"
#include "BST.h"
#include "AVL.h"
#include "Benchmark.h"

#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <limits>
#include <algorithm>
#include <random>
#include <stdexcept>

using namespace std;
using namespace std::chrono;

// ==========================================
// APPLICATION HEADER
// ==========================================

void displayHeader() {

    cout << "\n";
    cout << "============================================\n";
    cout << "       MULTI-EVENT TICKETING PLATFORM       \n";
    cout << "============================================\n";
}

// ==========================================
// LOAD ALL FOUR DATA STRUCTURES
// ==========================================

void loadAllStructures(
    const vector<Booking>& bookings,
    DynamicArray& array,
    LinkedList& linkedList,
    BST& bst,
    AVL& avl
) {

    cout << "\n============================================\n";
    cout << "          LOADING DATA STRUCTURES           \n";
    cout << "============================================\n";

    // 1. Dynamic Array

    cout << "\n[1/4] Loading Dynamic Array...\n";

    for (const Booking& booking : bookings) {
        array.append(booking);
    }

    cout << "Dynamic Array: "
         << array.size() << " records loaded.\n";

    // 2. Singly Linked List

    cout << "\n[2/4] Loading Singly Linked List...\n";

    for (const Booking& booking : bookings) {
        linkedList.append(booking);
    }

    cout << "Linked List: "
         << linkedList.size() << " records loaded.\n";

    // 3. Binary Search Tree

    cout << "\n[3/4] Loading Binary Search Tree...\n";

    // Shuffle insertion order to reduce degeneration
    // caused by sequential Booking IDs.

    vector<Booking> bstRecords = bookings;

    mt19937 generator(42);

    shuffle(
        bstRecords.begin(),
        bstRecords.end(),
        generator
    );

    for (const Booking& booking : bstRecords) {
        bst.insert(booking);
    }

    cout << "BST: "
         << bst.size() << " records loaded.\n";

    // 4. AVL Tree

    cout << "\n[4/4] Loading AVL Tree...\n";

    for (const Booking& booking : bookings) {
        avl.insert(booking);
    }

    cout << "AVL: "
         << avl.size() << " records loaded.\n";

    cout << "\n============================================\n";
    cout << "       ALL STRUCTURES LOADED SUCCESSFULLY   \n";
    cout << "============================================\n";
}

// ==========================================
// DISPLAY EXECUTION TIME
// ==========================================

void displayTime(double microseconds) {

    cout << "\nExecution Time: "
         << microseconds
         << " microseconds\n";
}

// ==========================================
// GENERIC DATA STRUCTURE MENU
// ==========================================

template <typename Structure>
void runStructureMenu(
    Structure& structure,
    const string& structureName
) {

    int choice = -1;

    do {

        cout << "\n============================================\n";
        cout << "             " << structureName << "\n";
        cout << "============================================\n";

        cout << "1. Display Bookings\n";
        cout << "2. Search Booking\n";
        cout << "3. Insert Booking\n";
        cout << "4. Delete Booking\n";
        cout << "5. Display Total Records\n";
        cout << "0. Back to Main Menu\n";

        cout << "\nEnter your choice: ";

        if (!(cin >> choice)) {

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            cout << "\nInvalid input! Enter a number.\n";
            continue;
        }

        switch (choice) {

            // DISPLAY BOOKINGS

            case 1: {

                cout << "\nDisplaying bookings...\n";

                structure.display(20);

                break;
            }

            // SEARCH BOOKING

            case 2: {

                int bookingID;

                cout << "\nEnter Booking ID: ";

                if (!(cin >> bookingID)) {

                    cin.clear();

                    cin.ignore(
                        numeric_limits<streamsize>::max(),
                        '\n'
                    );

                    cout << "\nInvalid Booking ID!\n";
                    break;
                }

                auto start = steady_clock::now();

                Booking* result = structure.search(bookingID);

                auto end = steady_clock::now();

                double elapsed =
                    duration<double, micro>(
                        end - start
                    ).count();

                if (result != nullptr) {

                    cout << "\nBooking found!\n";

                    result->display();
                }
                else {

                    cout << "\nBooking not found!\n";
                }

                displayTime(elapsed);

                break;
            }

            // INSERT BOOKING

            case 3: {

                int bookingID;
                int customerID;
                int eventID;
                int quantity;

                string customerName;
                string eventName;
                string bookingDate;
                string paymentStatus;

                cout << "\nEnter Booking ID: ";

                if (!(cin >> bookingID)) {

                    cin.clear();
                    cin.ignore(
                        numeric_limits<streamsize>::max(),
                        '\n'
                    );

                    cout << "Invalid Booking ID!\n";
                    break;
                }

                cout << "Enter Customer ID: ";

                if (!(cin >> customerID)) {

                    cin.clear();
                    cin.ignore(
                        numeric_limits<streamsize>::max(),
                        '\n'
                    );

                    cout << "Invalid Customer ID!\n";
                    break;
                }

                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n'
                );

                cout << "Enter Customer Name: ";
                getline(cin, customerName);

                cout << "Enter Event ID: ";

                if (!(cin >> eventID)) {

                    cin.clear();
                    cin.ignore(
                        numeric_limits<streamsize>::max(),
                        '\n'
                    );

                    cout << "Invalid Event ID!\n";
                    break;
                }

                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n'
                );

                cout << "Enter Event Name: ";
                getline(cin, eventName);

                cout << "Enter Ticket Quantity: ";

                if (!(cin >> quantity)) {

                    cin.clear();
                    cin.ignore(
                        numeric_limits<streamsize>::max(),
                        '\n'
                    );

                    cout << "Invalid quantity!\n";
                    break;
                }

                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n'
                );

                cout << "Enter Booking Date (YYYY-MM-DD): ";
                getline(cin, bookingDate);

                cout << "Enter Payment Status: ";
                getline(cin, paymentStatus);

                if (quantity <= 0) {

                    cout << "\nTicket quantity must be positive!\n";
                    break;
                }

                Booking newBooking(
                    bookingID,
                    customerID,
                    customerName,
                    eventID,
                    eventName,
                    quantity,
                    bookingDate,
                    paymentStatus
                );

                auto start = steady_clock::now();

                bool inserted = structure.insert(newBooking);

                auto end = steady_clock::now();

                double elapsed =
                    duration<double, micro>(
                        end - start
                    ).count();

                if (inserted) {

                    cout << "\nBooking inserted successfully!\n";
                }
                else {

                    cout << "\nDuplicate Booking ID! Insertion rejected.\n";
                }

                displayTime(elapsed);

                break;
            }

            // DELETE BOOKING

            case 4: {

                int bookingID;

                cout << "\nEnter Booking ID to delete: ";

                if (!(cin >> bookingID)) {

                    cin.clear();

                    cin.ignore(
                        numeric_limits<streamsize>::max(),
                        '\n'
                    );

                    cout << "\nInvalid Booking ID!\n";
                    break;
                }

                auto start = steady_clock::now();

                bool deleted = structure.remove(bookingID);

                auto end = steady_clock::now();

                double elapsed =
                    duration<double, micro>(
                        end - start
                    ).count();

                if (deleted) {

                    cout << "\nBooking deleted successfully!\n";
                }
                else {

                    cout << "\nBooking ID not found!\n";
                }

                displayTime(elapsed);

                break;
            }

            // TOTAL RECORDS

            case 5: {

                cout << "\nTotal records: "
                     << structure.size()
                     << '\n';

                break;
            }

            case 0:

                cout << "\nReturning to Event & Booking Management...\n";
                break;

            default:

                cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 0);
}

// ==========================================
// EVENT & BOOKING MANAGEMENT MENU
// ==========================================

void runManagementMenu(
    DynamicArray& array,
    LinkedList& linkedList,
    BST& bst,
    AVL& avl
) {

    int choice = -1;

    do {

        cout << "\n============================================\n";
        cout << "       EVENT & BOOKING MANAGEMENT\n";
        cout << "============================================\n";

        cout << "1. Dynamic Array\n";
        cout << "2. Singly Linked List\n";
        cout << "3. Binary Search Tree (BST)\n";
        cout << "4. AVL Tree\n";
        cout << "5. Display Dataset Information\n";
        cout << "0. Back to Main Menu\n";

        cout << "\nEnter choice: ";

        if (!(cin >> choice)) {

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            cout << "\nInvalid input! Enter a number.\n";
            continue;
        }

        switch (choice) {

            case 1:

                runStructureMenu(array, "DYNAMIC ARRAY");
                break;

            case 2:

                runStructureMenu(linkedList, "SINGLY LINKED LIST");
                break;

            case 3:

                runStructureMenu(bst, "BINARY SEARCH TREE");
                break;

            case 4:

                runStructureMenu(avl, "AVL TREE");
                break;

            case 5: {

                cout << "\n========== DATASET INFORMATION ==========\n";

                cout << "Total structures: 4\n";

                cout << "Dynamic Array records: "
                     << array.size() << '\n';

                cout << "Linked List records: "
                     << linkedList.size() << '\n';

                cout << "BST records: "
                     << bst.size() << '\n';

                cout << "AVL records: "
                     << avl.size() << '\n';

                cout << "AVL tree height: "
                     << avl.getTreeHeight() << '\n';

                cout << "=========================================\n";

                break;
            }

            case 0:

                cout << "\nReturning to Main Menu...\n";
                break;

            default:

                cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 0);
}

// ==========================================
// MAIN FUNCTION
// ==========================================

int main() {

    displayHeader();

    // DATASET PATH

    string filename;

    cout << "\nEnter dataset path";
    cout << " (Press Enter for default): ";

    getline(cin, filename);

    if (filename.empty()) {
        filename = "data/bookings_100k.csv";
    }

    // CREATE DATA STRUCTURES

    DynamicArray array;
    LinkedList linkedList;
    BST bst;
    AVL avl;

    // LOAD DATASET

    vector<Booking> bookings;

    try {

        cout << "\nReading dataset...\n";

        bookings = DatasetLoader::loadCSV(filename);

        if (bookings.empty()) {

            cout << "\nDataset contains no booking records.\n";
            return 1;
        }

        cout << "\nDataset loaded successfully!\n";

        cout << "Total bookings: "
             << bookings.size()
             << '\n';

        // LOAD ALL FOUR STRUCTURES

        loadAllStructures(
            bookings,
            array,
            linkedList,
            bst,
            avl
        );

    }
    catch (const exception& error) {

        cerr << "\nApplication error: "
             << error.what()
             << '\n';

        return 1;
    }

    // ======================================
    // MAIN MENU
    // ======================================

    int choice = -1;

    do {

        cout << "\n============================================\n";
        cout << "       MULTI-EVENT TICKETING PLATFORM\n";
        cout << "============================================\n";

        cout << "1. Event & Booking Management\n";
        cout << "2. Run Benchmarks\n";
        cout << "0. Exit\n";

        cout << "\nEnter choice: ";

        if (!(cin >> choice)) {

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            cout << "\nInvalid input! Enter a number.\n";
            continue;
        }

        switch (choice) {

            // EVENT & BOOKING MANAGEMENT

            case 1:

                runManagementMenu(
                    array,
                    linkedList,
                    bst,
                    avl
                );

                break;

            // RUN BENCHMARKS

            case 2: {

                cout << "\n============================================\n";
                cout << "             RUNNING BENCHMARKS\n";
                cout << "============================================\n";

                try {

                    Benchmark::runAll(
                        bookings,
                        "benchmarks/results.csv"
                    );

                    cout << "\nBenchmark results saved successfully!\n";

                }
                catch (const exception& error) {

                    cerr << "\nBenchmark error: "
                         << error.what()
                         << '\n';
                }

                break;
            }

            // EXIT

            case 0:

                cout << "\nThank you for using the platform!\n";
                break;

            default:

                cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
