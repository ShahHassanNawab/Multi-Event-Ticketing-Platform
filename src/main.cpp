#include <iostream>
#include <string>
#include <limits>

#include "../include/TicketingPlatform.h"
#include "../include/BenchmarkLab.h"

using namespace std;


// =========================================
// INPUT HELPER FUNCTIONS
// =========================================

// Read an integer safely
int readInt(string message) {

    int value;

    while (true) {

        cout << message;

        if (cin >> value) {

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            return value;
        }

        cout << "\nInvalid input! Enter a number.\n";

        cin.clear();

        cin.ignore(
            numeric_limits<streamsize>::max(),
            '\n'
        );
    }
}


// Read a complete line
string readString(string message) {

    string value;

    cout << message;

    getline(cin, value);

    return value;
}


// =========================================
// ADMIN LOGIN
// =========================================

bool adminLogin() {

    const string ADMIN_USERNAME = "admin";
    const string ADMIN_PASSWORD = "12345";

    cout << "\n====================================\n";
    cout << "            ADMIN LOGIN\n";
    cout << "====================================\n";

    string username = readString("Username: ");

    string password = readString("Password: ");

    if (username == ADMIN_USERNAME &&
        password == ADMIN_PASSWORD) {

        cout << "\nAdmin login successful!\n";

        return true;
    }

    cout << "\nIncorrect username or password!\n";

    return false;
}