
#ifndef EVENT_H
#define EVENT_H

#include <iostream>
#include <string>
#include "WaitQueue.h"

using namespace std;

class Event {

public:

    static const int MAX_SEATS = 500;

    int eventID;
    string eventName;
    string date;
    string venue;

    int totalSeats;

    // true means available, false means occupied
    bool seats[MAX_SEATS];

    // Every event has its own waiting queue
    WaitQueue waitlist;

    // Default constructor
    Event() {

        eventID = 0;
        eventName = "";
        date = "";
        venue = "";

        totalSeats = 0;

        for (int i = 0; i < MAX_SEATS; i++) {
            seats[i] = false;
        }
    }

    // Parameterized constructor
    Event(int id, string name, string eventDate,
          string eventVenue, int capacity = 500)
        : waitlist() {

        eventID = id;
        eventName = name;
        date = eventDate;
        venue = eventVenue;

        // Event capacity must be between 1 and 500
        if (capacity < 1 || capacity > MAX_SEATS) {
            totalSeats = 0;
        }
        else {
            totalSeats = capacity;
        }

        // Initially, every seat is available
        for (int i = 0; i < MAX_SEATS; i++) {
            seats[i] = (i < totalSeats);
        }
    }

    // Display event information
    void displayEvent() const {

        cout << "\nEvent ID: " << eventID;
        cout << "\nEvent Name: " << eventName;
        cout << "\nDate: " << date;
        cout << "\nVenue: " << venue;
        cout << "\nTotal Seats: " << totalSeats;
        cout << "\nAvailable Seats: "
             << getAvailableSeats();

        cout << "\n---------------------------\n";
    }

    // Check whether a seat is available
    bool isSeatAvailable(int seatNumber) const {

        if (seatNumber < 1 || seatNumber > totalSeats)
            return false;

        return seats[seatNumber - 1];
    }

    // Reserve a seat
    bool reserveSeat(int seatNumber) {

        if (!isSeatAvailable(seatNumber)) {
            return false;
        }

        seats[seatNumber - 1] = false;

        return true;
    }

    // Release a previously occupied seat
    bool releaseSeat(int seatNumber) {

        if (seatNumber < 1 || seatNumber > totalSeats)
            return false;

        // Cannot release an already available seat
        if (seats[seatNumber - 1]) {
            return false;
        }

        seats[seatNumber - 1] = true;

        return true;
    }

    // Count available seats
    int getAvailableSeats() const {

        int available = 0;

        for (int i = 0; i < totalSeats; i++) {

            if (seats[i]) {
                available++;
            }
        }

        return available;
    }

    // Display available seat numbers
    void displayAvailableSeats() const {

        cout << "\n===== AVAILABLE SEATS =====\n";

        bool found = false;

        for (int i = 0; i < totalSeats; i++) {

            if (seats[i]) {

                cout << i + 1 << "  ";

                found = true;
            }
        }

        if (!found) {
            cout << "No seats available.";
        }

        cout << "\n";
    }
};

#endif
