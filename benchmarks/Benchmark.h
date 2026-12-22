
#ifndef BENCHMARK_H
#define BENCHMARK_H

#include <string>
#include <vector>
#include "../include/Booking.h"

class Benchmark {
public:
    static void runAll(
        const std::vector<Booking>& records,
        const std::string& outputFile = "benchmarks/results.csv"
    );
};

#endif
