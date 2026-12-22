
#include "Benchmark.h"

#include "../include/Array.h"
#include "../include/LinkedList.h"
#include "../include/BST.h"
#include "../include/AVL.h"
#include "../benchmarks/Benchmark.h"

#include <iostream>
#include <fstream>
#include <chrono>
#include <algorithm>
#include <stdexcept>

using namespace std;
using namespace chrono;

namespace {

const int TRIALS = 5;
const int MAX_OPERATIONS = 1000;

// Load records into each data structure.
void loadData(DynamicArray& ds, const vector<Booking>& records) {
    for (const auto& booking : records)
        ds.append(booking);
}

void loadData(LinkedList& ds, const vector<Booking>& records) {
    for (const auto& booking : records)
        ds.append(booking);
}

void loadData(BST& ds, const vector<Booking>& records) {
    for (const auto& booking : records)
        ds.insert(booking);
}

void loadData(AVL& ds, const vector<Booking>& records) {
    for (const auto& booking : records)
        ds.insert(booking);
}

// Measure search, insertion and deletion.
template <typename DS>
void benchmarkStructure(
    const string& name,
    const vector<Booking>& records,
    ofstream& file
) {
    int operations = min(
        static_cast<int>(records.size()),
        MAX_OPERATIONS
    );

    if (operations == 0)
        return;

    double searchTotal = 0;
    double insertTotal = 0;
    double deleteTotal = 0;

    int maxID = records.front().bookingID;

    for (const auto& booking : records)
        maxID = max(maxID, booking.bookingID);

    // Five independent trials.
    for (int trial = 0; trial < TRIALS; trial++) {

        // SEARCH
        {
            DS ds;
            loadData(ds, records);

            auto start = steady_clock::now();

            for (int i = 0; i < operations; i++) {
                int id = records[i].bookingID;
                ds.search(id);
            }

            auto end = steady_clock::now();

            searchTotal += duration<double, milli>(
                end - start
            ).count();
        }

        // INSERTION
        {
            DS ds;
            loadData(ds, records);

            auto start = steady_clock::now();

            for (int i = 0; i < operations; i++) {
                Booking newBooking = records.front();
                newBooking.bookingID = maxID + i + 1;

                ds.insert(newBooking);
            }

            auto end = steady_clock::now();

            insertTotal += duration<double, milli>(
                end - start
            ).count();
        }

        // DELETION
        {
            DS ds;
            loadData(ds, records);

            auto start = steady_clock::now();

            for (int i = 0; i < operations; i++) {
                ds.remove(records[i].bookingID);
            }

            auto end = steady_clock::now();

            deleteTotal += duration<double, milli>(
                end - start
            ).count();
        }
    }

    double averageSearch = searchTotal / TRIALS;
    double averageInsert = insertTotal / TRIALS;
    double averageDelete = deleteTotal / TRIALS;

    file << name << ",Search," << records.size()
         << "," << operations << "," << averageSearch << '\n';

    file << name << ",Insertion," << records.size()
         << "," << operations << "," << averageInsert << '\n';

    file << name << ",Deletion," << records.size()
         << "," << operations << "," << averageDelete << '\n';

    cout << "\n" << name << " benchmark completed.";
}

} // namespace

void Benchmark::runAll(
    const vector<Booking>& records,
    const string& outputFile
) {
    if (records.empty()) {
        cout << "\nNo records available for benchmarking.\n";
        return;
    }

    ofstream file(outputFile);

    if (!file.is_open()) {
        throw runtime_error(
            "Could not open benchmark results file: " + outputFile
        );
    }

    file << "DataStructure,Operation,DatasetSize,"
         << "Operations,Time_ms\n";

    cout << "\n====================================\n";
    cout << "       PERFORMANCE BENCHMARK        \n";
    cout << "====================================\n";

    cout << "\nDataset records: " << records.size();
    cout << "\nTrials per operation: " << TRIALS;
    cout << "\nOperations per trial: "
         << min(static_cast<int>(records.size()), MAX_OPERATIONS);

    cout << "\n\nTesting data structures...\n";

    benchmarkStructure<DynamicArray>(
        "Dynamic Array", records, file
    );

    benchmarkStructure<LinkedList>(
        "Linked List", records, file
    );

    benchmarkStructure<BST>(
        "BST", records, file
    );

    benchmarkStructure<AVL>(
        "AVL Tree", records, file
    );

    file.close();

    cout << "\n\n====================================\n";
    cout << "Benchmark completed successfully!\n";
    cout << "Results saved to: " << outputFile;
    cout << "\n====================================\n";
}
