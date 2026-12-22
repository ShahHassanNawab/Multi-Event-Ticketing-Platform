
#ifndef DATASET_LOADER_H
#define DATASET_LOADER_H

#include "Booking.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <stdexcept>

class DatasetLoader {

private:

    // Split a CSV row while respecting quoted fields.
    static std::vector<std::string> parseCSVLine(
        const std::string& line
    ) {

        std::vector<std::string> fields;

        std::string field;
        bool insideQuotes = false;

        for (size_t i = 0; i < line.size(); i++) {

            char ch = line[i];

            if (ch == '"') {

                if (insideQuotes &&
                    i + 1 < line.size() &&
                    line[i + 1] == '"') {

                    field += '"';
                    i++;
                }
                else {
                    insideQuotes = !insideQuotes;
                }
            }

            else if (ch == ',' && !insideQuotes) {

                fields.push_back(field);
                field.clear();
            }

            else {
                field += ch;
            }
        }

        if (insideQuotes) {
            throw std::runtime_error(
                "Invalid CSV row: unmatched quotation mark."
            );
        }

        fields.push_back(field);

        return fields;
    }

public:

    static std::vector<Booking> loadCSV(
        const std::string& filename
    ) {

        std::vector<Booking> bookings;

        std::ifstream file(filename);

        if (!file.is_open()) {

            throw std::runtime_error(
                "Unable to open dataset: " + filename
            );
        }

        std::string line;

        // Skip CSV header.
        if (!std::getline(file, line)) {
            throw std::runtime_error("Dataset is empty.");
        }

        size_t lineNumber = 1;

        while (std::getline(file, line)) {

            lineNumber++;

            if (line.empty()) {
                continue;
            }

            try {

                std::vector<std::string> fields =
                    parseCSVLine(line);

                if (fields.size() != 8) {

                    throw std::runtime_error(
                        "Expected 8 columns."
                    );
                }

                Booking booking(

                    std::stoi(fields[0]),
                    std::stoi(fields[1]),
                    fields[2],
                    std::stoi(fields[3]),
                    fields[4],
                    std::stoi(fields[5]),
                    fields[6],
                    fields[7]

                );

                bookings.push_back(booking);
            }

            catch (const std::exception& error) {

                throw std::runtime_error(
                    "CSV error at line " +
                    std::to_string(lineNumber) +
                    ": " + error.what()
                );
            }
        }

        file.close();

        std::cout
            << "\nDataset loaded successfully!"
            << "\nTotal bookings: "
            << bookings.size()
            << '\n';

        return bookings;
    }
};

#endif
