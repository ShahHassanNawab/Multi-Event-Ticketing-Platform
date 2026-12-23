
#include "Benchmark.h"

#include "Array.h"
#include "LinkedList.h"
#include "BST.h"
#include "AVL.h"

#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

using Clock = std::chrono::high_resolution_clock;

// Convert elapsed time into milliseconds.
double elapsedMilliseconds(
    const Clock::time_point& start,
    const Clock::time_point& end
) {
    return std::chrono::duration<double, std::milli>(
        end - start
    ).count();
}

// Calculate dynamic string memory.
size_t calculateStringMemory(
    const std::vector<Booking>& records
) {
    size_t total = 0;

    for (const Booking& booking : records) {
        total += booking.customerName.capacity() + 1;
        total += booking.eventName.capacity() + 1;
        total += booking.bookingDate.capacity() + 1;
        total += booking.paymentStatus.capacity() + 1;
    }

    return total;
}

// Estimate Dynamic Array memory.
double estimateArrayMemory(
    const DynamicArray& array,
    const std::vector<Booking>& records
) {
    size_t memory =
        array.getCapacity() * sizeof(Booking);

    memory += calculateStringMemory(records);

    return static_cast<double>(memory) / (1024.0 * 1024.0);
}

// Estimate Linked List memory.
double estimateLinkedListMemory(
    const LinkedList& list,
    const std::vector<Booking>& records
) {
    size_t nodeSize =
        sizeof(Booking) + sizeof(void*) + 16;

    size_t memory = list.size() * nodeSize;

    memory += calculateStringMemory(records);

    return static_cast<double>(memory) / (1024.0 * 1024.0);
}

// Estimate BST memory.
double estimateBSTMemory(
    const BST& tree,
    const std::vector<Booking>& records
) {
    size_t nodeSize =
        sizeof(Booking) + (2 * sizeof(void*)) + 16;

    size_t memory = tree.size() * nodeSize;

    memory += calculateStringMemory(records);

    return static_cast<double>(memory) / (1024.0 * 1024.0);
}

// Estimate AVL memory.
double estimateAVLMemory(
    const AVL& tree,
    const std::vector<Booking>& records
) {
    size_t nodeSize =
        sizeof(Booking) +
        (2 * sizeof(void*)) +
        sizeof(int) + 16;

    size_t memory = tree.size() * nodeSize;

    memory += calculateStringMemory(records);

    return static_cast<double>(memory) / (1024.0 * 1024.0);
}

// Benchmark one data structure.
template <
    typename Structure,
    typename InsertFunction,
    typename SearchFunction,
    typename RemoveFunction,
    typename MemoryFunction
>
void benchmarkStructure(
    const std::vector<Booking>& records,
    const std::vector<int>& searchIDs,
    const std::vector<int>& deleteIDs,
    const std::string& structureName,
    const std::string& inputOrder,
    std::ofstream& output,
    InsertFunction insertFunction,
    SearchFunction searchFunction,
    RemoveFunction removeFunction,
    MemoryFunction memoryFunction
) {

    Structure structure;

    // ==================================
    // 1. INSERTION TIME
    // ==================================

    auto insertStart = Clock::now();

    for (const Booking& booking : records) {
        insertFunction(structure, booking);
    }

    auto insertEnd = Clock::now();

    double insertionTime =
        elapsedMilliseconds(insertStart, insertEnd);

    // ==================================
    // 2. MEMORY ESTIMATION
    // ==================================

    double memoryUsage =
        memoryFunction(structure, records);

    // ==================================
    // 3. SEARCH TIME
    // ==================================

    size_t searchHits = 0;

    auto searchStart = Clock::now();

    for (int bookingID : searchIDs) {

        if (searchFunction(structure, bookingID) != nullptr) {
            searchHits++;
        }
    }

    auto searchEnd = Clock::now();

    double searchTime =
        elapsedMilliseconds(searchStart, searchEnd);

    // ==================================
    // 4. DELETION TIME
    // ==================================

    size_t deleteHits = 0;

    auto deleteStart = Clock::now();

    for (int bookingID : deleteIDs) {

        if (removeFunction(structure, bookingID)) {
            deleteHits++;
        }
    }

    auto deleteEnd = Clock::now();

    double deletionTime =
        elapsedMilliseconds(deleteStart, deleteEnd);

    double operationsTime =
        searchTime + deletionTime;

    // ==================================
    // 5. SAVE CSV RESULTS
    // ==================================

    output
        << records.size() << ","
        << structureName << ","
        << inputOrder << ","
        << std::fixed << std::setprecision(6)
        << insertionTime << ","
        << searchTime << ","
        << deletionTime << ","
        << operationsTime << ","
        << memoryUsage << ","
        << searchIDs.size() << ","
        << deleteIDs.size()
        << "\n";

    output.flush();

    // ==================================
    // 6. DISPLAY ONE TABLE ROW
    // ==================================

    std::cout
        << "| "
        << std::left << std::setw(15) << structureName
        << "| "
        << std::right << std::fixed << std::setprecision(3)
        << std::setw(12) << insertionTime
        << " | "
        << std::setw(11) << searchTime
        << " | "
        << std::setw(11) << deletionTime
        << " | "
        << std::setw(11) << operationsTime
        << " | "
        << std::setw(10) << memoryUsage
        << " MB |\n";

    // Display validation information separately.
    std::cout
        << "  Successful searches: " << searchHits
        << " / " << searchIDs.size()
        << " | Successful deletions: " << deleteHits
        << " / " << deleteIDs.size()
        << "\n";
}

// ==========================================
// MAIN BENCHMARK FUNCTION
// ==========================================

void Benchmark::runAll(
    const std::vector<Booking>& records,
    const std::string& outputFile
) {

    if (records.empty()) {
        std::cout
            << "\nNo records available for benchmarking.\n";
        return;
    }

    std::ofstream output(outputFile, std::ios::trunc);

    if (!output.is_open()) {
        throw std::runtime_error(
            "Unable to create benchmark results file: " +
            outputFile
        );
    }

    // CSV header.
    output
        << "DatasetSize,"
        << "DataStructure,"
        << "InputOrder,"
        << "InsertTime_ms,"
        << "SearchTime_ms,"
        << "DeleteTime_ms,"
        << "OperationsTime_ms,"
        << "Memory_MB,"
        << "SearchQueries,"
        << "DeleteQueries\n";

    // ==================================
    // 1. DATASET SIZES
    // ==================================

    std::vector<size_t> datasetSizes = {
        10000,
        25000,
        50000,
        100000
    };

    datasetSizes.erase(
        std::remove_if(
            datasetSizes.begin(),
            datasetSizes.end(),
            [&records](size_t size) {
                return size > records.size();
            }
        ),
        datasetSizes.end()
    );

    if (datasetSizes.empty() ||
        datasetSizes.back() != records.size()) {

        datasetSizes.push_back(records.size());
    }

    std::cout
        << "\n============================================================\n"
        << "              DATA STRUCTURE BENCHMARK\n"
        << "============================================================\n";

    std::cout << "Available Records: "
              << records.size() << "\n";

    // ==================================
    // 2. RUN EACH DATASET SIZE
    // ==================================

    for (size_t datasetSize : datasetSizes) {

        std::vector<Booking> sortedRecords(
            records.begin(),
            records.begin() + datasetSize
        );

        std::sort(
            sortedRecords.begin(),
            sortedRecords.end(),
            [](const Booking& a, const Booking& b) {
                return a.bookingID < b.bookingID;
            }
        );

        std::vector<Booking> shuffledRecords =
            sortedRecords;

        std::mt19937 generator(42);

        std::shuffle(
            shuffledRecords.begin(),
            shuffledRecords.end(),
            generator
        );

        // ==================================
        // 3. PREPARE SEARCH AND DELETE IDS
        // ==================================

        std::vector<int> searchIDs;
        std::vector<int> deleteIDs;

        size_t searchCount =
            std::min(static_cast<size_t>(1000), datasetSize);

        size_t deleteCount =
            std::min(static_cast<size_t>(100), datasetSize);

        for (size_t i = 0; i < searchCount; i++) {

            size_t index =
                (i * datasetSize) / searchCount;

            searchIDs.push_back(
                sortedRecords[index].bookingID
            );
        }

        for (size_t i = 0; i < deleteCount; i++) {

            size_t index =
                (i * datasetSize) / deleteCount;

            deleteIDs.push_back(
                sortedRecords[index].bookingID
            );
        }

        // ==================================
        // 4. SORTED AND SHUFFLED TESTS
        // ==================================

        for (int order = 0; order < 2; order++) {

            const std::vector<Booking>& testRecords =
                (order == 0)
                ? sortedRecords
                : shuffledRecords;

            std::string inputOrder =
                (order == 0) ? "Sorted" : "Shuffled";

            // Table heading.
            std::cout
                << "\n\n============================================================\n";

            std::cout << "Dataset Size: "
                      << datasetSize << "\n";

            std::cout << "Input Order: "
                      << inputOrder << "\n";

            std::cout
                << "============================================================\n";

            // Table columns.
            std::cout
                << "| "
                << std::left << std::setw(15) << "Data Structure"
                << "| " << std::right << std::setw(12) << "Insert (ms)"
                << " | " << std::setw(11) << "Search (ms)"
                << " | " << std::setw(11) << "Delete (ms)"
                << " | " << std::setw(11) << "Operations"
                << " | " << std::setw(10) << "Memory"
                << " |\n";

            std::cout
                << "--------------------------------------------------------------------------------\n";

            // ==================================
            // DYNAMIC ARRAY
            // ==================================

            benchmarkStructure<DynamicArray>(
                testRecords,
                searchIDs,
                deleteIDs,
                "Dynamic Array",
                inputOrder,
                output,

                [](DynamicArray& s, const Booking& b) {
                    s.append(b);
                },

                [](DynamicArray& s, int id) {
                    return s.search(id);
                },

                [](DynamicArray& s, int id) {
                    return s.remove(id);
                },

                estimateArrayMemory
            );

            // ==================================
            // LINKED LIST
            // ==================================

            benchmarkStructure<LinkedList>(
                testRecords,
                searchIDs,
                deleteIDs,
                "Linked List",
                inputOrder,
                output,

                [](LinkedList& s, const Booking& b) {
                    s.append(b);
                },

                [](LinkedList& s, int id) {
                    return s.search(id);
                },

                [](LinkedList& s, int id) {
                    return s.remove(id);
                },

                estimateLinkedListMemory
            );

            // ==================================
            // BINARY SEARCH TREE
            // ==================================

            benchmarkStructure<BST>(
                testRecords,
                searchIDs,
                deleteIDs,
                "BST",
                inputOrder,
                output,

                [](BST& s, const Booking& b) {
                    s.insert(b);
                },

                [](BST& s, int id) {
                    return s.search(id);
                },

                [](BST& s, int id) {
                    return s.remove(id);
                },

                estimateBSTMemory
            );

            // ==================================
            // AVL TREE
            // ==================================

            benchmarkStructure<AVL>(
                testRecords,
                searchIDs,
                deleteIDs,
                "AVL",
                inputOrder,
                output,

                [](AVL& s, const Booking& b) {
                    s.insert(b);
                },

                [](AVL& s, int id) {
                    return s.search(id);
                },

                [](AVL& s, int id) {
                    return s.remove(id);
                },

                estimateAVLMemory
            );

            std::cout
                << "--------------------------------------------------------------------------------\n";
        }
    }

    output.close();

    std::cout
        << "\n============================================================\n"
        << "               BENCHMARK COMPLETED\n"
        << "============================================================\n";

    std::cout << "Results saved to: "
              << outputFile << "\n";
}
