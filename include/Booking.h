
#ifndef BOOKING_H
#define BOOKING_H

#include <iostream>
#include <string>

struct Booking {

    int bookingID;
    int customerID;
    std::string customerName;

    int eventID;
    std::string eventName;

    int ticketQuantity;
    std::string bookingDate;
    std::string paymentStatus;

    Booking()
        : bookingID(0),
          customerID(0),
          eventID(0),
          ticketQuantity(0) {}

    Booking(
        int bookingID,
        int customerID,
        const std::string& customerName,
        int eventID,
        const std::string& eventName,
        int ticketQuantity,
        const std::string& bookingDate,
        const std::string& paymentStatus
    )
        : bookingID(bookingID),
          customerID(customerID),
          customerName(customerName),
          eventID(eventID),
          eventName(eventName),
          ticketQuantity(ticketQuantity),
          bookingDate(bookingDate),
          paymentStatus(paymentStatus) {}

    void display() const {

        std::cout << "\n-----------------------------\n";

        std::cout << "Booking ID: " << bookingID << '\n';
        std::cout << "Customer ID: " << customerID << '\n';
        std::cout << "Customer Name: " << customerName << '\n';
        std::cout << "Event ID: " << eventID << '\n';
        std::cout << "Event Name: " << eventName << '\n';
        std::cout << "Ticket Quantity: " << ticketQuantity << '\n';
        std::cout << "Booking Date: " << bookingDate << '\n';
        std::cout << "Payment Status: " << paymentStatus << '\n';

        std::cout << "-----------------------------\n";
    }
};

#endif
