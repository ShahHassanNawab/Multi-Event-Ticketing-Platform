
#ifndef BOOKING_H
#define BOOKING_H

#include <iostream>
#include <string>
using namespace std;

// Stores the information about one ticket booking
struct Booking {
    int ticketID;
    int customerID;
    int eventID;
    int seatNumber;
    bool isActive;

    // Default constructor
    Booking() {
        ticketID = 0;
        customerID = 0;
        eventID = 0;
        seatNumber = 0;
        isActive = false;
    }

    // Parameterized constructor
    Booking(int tID, int cID, int eID, int seat) {
        ticketID = tID;
        customerID = cID;
        eventID = eID;
        seatNumber = seat;
        isActive = true;
    }
};

// Stores a cancelled booking for the Undo Stack
struct UndoRecord {
    Booking cancelledBooking;

    UndoRecord() {}

    UndoRecord(const Booking& booking) {
        cancelledBooking = booking;
    }
};

// Displays ticket information
inline void displayBooking(const Booking& booking) {

    cout << "\nTicket ID: " << booking.ticketID;
    cout << "\nCustomer ID: " << booking.customerID;
    cout << "\nEvent ID: " << booking.eventID;
    cout << "\nSeat Number: " << booking.seatNumber;

    if (booking.isActive)
        cout << "\nStatus: Active\n";
    else
        cout << "\nStatus: Cancelled\n";
}

#endif
