#include <iostream>
#include <string>
#include <stdexcept>
#include "HotelManager.h"

using namespace std;

string readLine(const string& prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s)) throw runtime_error("Input stream closed.");
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

int readInt(const string& prompt) {
    string s = readLine(prompt);
    if (s.empty()) throw invalid_argument("Input cannot be empty.");
    size_t pos = 0;
    int val = stoi(s, &pos);
    if (pos != s.length()) throw invalid_argument("Please enter a valid whole number.");
    return val;
}

double readDouble(const string& prompt) {
    string s = readLine(prompt);
    if (s.empty()) throw invalid_argument("Input cannot be empty.");
    size_t pos = 0;
    double val = stod(s, &pos);
    if (pos != s.length()) throw invalid_argument("Please enter a valid amount.");
    return val;
}

int login() {
    cout << "\n=============================================\n";
    cout << "        HOTEL MANAGEMENT SYSTEM LOGIN\n";
    cout << "=============================================\n";
    cout << "  Admin: admin / 1234  |  Staff: staff / 1111\n";
    cout << "---------------------------------------------\n";

    for (int i = 1; i <= 3; ++i) {
        string user = readLine("Username: ");
        string pass = readLine("Password: ");
        if (user == "admin" && pass == "1234") return 1; // Admin
        if (user == "staff" && pass == "1111") return 2; // Receptionist
        cout << "[Invalid Login] Attempt " << i << "/3 failed.\n";
    }
    return 0;
}

// ==================== SUB-MENU 1: ROOM MANAGEMENT ====================
void roomMenu(HotelManager& hotel, int role) {
    while (true) {
        cout << "\n--- ROOM MANAGEMENT ---\n";
        cout << " 1. View All Rooms, Tariff & GST\n";
        cout << " 2. Housekeeping (Clean / Maintenance)\n";
        cout << " 3. Add New Room [Admin]\n";
        cout << " 4. Delete Room [Admin]\n";
        cout << " 0. Back to Main Menu\n";

        try {
            int ch = readInt("Select option: ");
            if (ch == 0) break;

            if (ch == 1) {
                hotel.displayRooms();
            } else if (ch == 2) {
                int rNo = readInt("Room Number: ");
                int st = readInt("Set Status (1. Clean & Available | 2. Under Maintenance): ");
                hotel.updateHousekeeping(rNo, st);
                cout << "[Success] Room status updated!\n";
            } else if (ch == 3) {
                if (role != 1) throw runtime_error("Access Denied: Admin login required.");
                int type = readInt("Type (1. Standard [5% GST] | 2. Deluxe [12% GST] | 3. Suite [18% GST]): ");
                int rNo = readInt("Room Number: ");
                double rate = readDouble("Rate per Night (Rs.): ");
                hotel.addRoom(type, rNo, rate);
                cout << "[Success] Room " << rNo << " added!\n";
            } else if (ch == 4) {
                if (role != 1) throw runtime_error("Access Denied: Admin login required.");
                int rNo = readInt("Room Number to Delete: ");
                hotel.deleteRoom(rNo);
                cout << "[Success] Room " << rNo << " deleted!\n";
            } else {
                cout << "[Warning] Invalid option.\n";
            }
        } catch (const exception& e) {
            cout << "[Error] " << e.what() << "\n";
        }
    }
}

// ==================== SUB-MENU 2: BOOKING & CHECK-IN ====================
void bookingMenu(HotelManager& hotel) {
    while (true) {
        cout << "\n--- BOOKING & CHECK-IN ---\n";
        cout << " 1. New Advance Booking (Date-to-Date)\n";
        cout << " 2. Direct Walk-In Check-In\n";
        cout << " 3. Check-In from Advance Booking ID\n";
        cout << " 4. View All Bookings\n";
        cout << " 5. Cancel Advance Booking\n";
        cout << " 0. Back to Main Menu\n";

        try {
            int ch = readInt("Select option: ");
            if (ch == 0) break;

            if (ch == 1 || ch == 2) {
                bool isWalkIn = (ch == 2);
                int rNo = readInt("Room Number: ");
                Date inD = Date::parse(readLine("Check-In Date (DD-MM-YYYY): "));
                Date outD = Date::parse(readLine("Check-Out Date (DD-MM-YYYY): "));
                string name = readLine("Guest Name: ");
                string phone = readLine("10-Digit Phone: ");
                string idProof = readLine("ID Proof (Aadhaar/PAN): ");

                int bId = hotel.createBooking(rNo, name, phone, idProof, inD, outD, isWalkIn);
                cout << "[Success] " << (isWalkIn ? "Walk-In Check-In" : "Advance Booking")
                     << " Confirmed! Booking ID: #" << bId << "\n";
            } else if (ch == 3) {
                int bId = readInt("Enter Advance Booking ID: ");
                hotel.checkInReservation(bId);
                cout << "[Success] Guest Checked-In!\n";
            } else if (ch == 4) {
                hotel.viewBookings();
            } else if (ch == 5) {
                int bId = readInt("Enter Booking ID to Cancel: ");
                hotel.cancelBooking(bId);
                cout << "[Success] Booking Cancelled!\n";
            } else {
                cout << "[Warning] Invalid option.\n";
            }
        } catch (const exception& e) {
            cout << "[Error] " << e.what() << "\n";
        }
    }
}

// ==================== SUB-MENU 3: BILLING & ROOM SERVICE ====================
void billingMenu(HotelManager& hotel) {
    while (true) {
        cout << "\n--- BILLING & ROOM SERVICE ---\n";
        cout << " 1. Add Room Service / Food Charge\n";
        cout << " 2. Check-Out & Generate GST Invoice\n";
        cout << " 0. Back to Main Menu\n";

        try {
            int ch = readInt("Select option: ");
            if (ch == 0) break;

            if (ch == 1) {
                int rNo = readInt("Occupied Room Number: ");
                double amt = readDouble("Service / Food Amount (Rs.): ");
                hotel.addServiceCharge(rNo, amt);
                cout << "[Success] Charge added to Room " << rNo << "!\n";
            } else if (ch == 2) {
                int rNo = readInt("Occupied Room Number for Check-Out: ");
                hotel.checkoutRoom(rNo);
                cout << "[Success] Check-out complete! Room moved to Cleaning.\n";
            } else {
                cout << "[Warning] Invalid option.\n";
            }
        } catch (const exception& e) {
            cout << "[Error] " << e.what() << "\n";
        }
    }
}

// ==================== SUB-MENU 4: SEARCH & GUEST RECORDS ====================
void searchMenu(HotelManager& hotel) {
    while (true) {
        cout << "\n--- SEARCH & GUEST RECORDS ---\n";
        cout << " 1. Search by Room Number\n";
        cout << " 2. Search by Guest Name / Phone\n";
        cout << " 3. View Repeat Guest Stay History\n";
        cout << " 0. Back to Main Menu\n";

        try {
            int ch = readInt("Select option: ");
            if (ch == 0) break;

            if (ch == 1) {
                hotel.search(readInt("Enter Room Number: "));
            } else if (ch == 2) {
                hotel.search(readLine("Enter Guest Name or Phone: "));
            } else if (ch == 3) {
                hotel.showGuestHistory();
            } else {
                cout << "[Warning] Invalid option.\n";
            }
        } catch (const exception& e) {
            cout << "[Error] " << e.what() << "\n";
        }
    }
}

// ==================== SUB-MENU 5: REPORTS & ACCOUNT ====================
void reportMenu(HotelManager& hotel, int& role) {
    while (true) {
        cout << "\n--- REPORTS & ACCOUNT ---\n";
        cout << " 1. Hotel Occupancy & Revenue Report\n";
        cout << " 2. Switch Role (Admin <-> Staff)\n";
        cout << " 0. Back to Main Menu\n";

        try {
            int ch = readInt("Select option: ");
            if (ch == 0) break;

            if (ch == 1) {
                hotel.showSummaryReport();
            } else if (ch == 2) {
                int newRole = login();
                if (newRole != 0) {
                    role = newRole;
                    cout << "[Success] Switched role to " << (role == 1 ? "ADMIN" : "STAFF") << "!\n";
                }
            } else {
                cout << "[Warning] Invalid option.\n";
            }
        } catch (const exception& e) {
            cout << "[Error] " << e.what() << "\n";
        }
    }
}

// ==================== MAIN MENU ====================
int main() {
    try {
        int role = login();
        if (role == 0) {
            cout << "Too many failed attempts. Exiting.\n";
            return 0;
        }

        HotelManager hotel;

        while (true) {
            cout << "\n=============================================\n";
            cout << "   HOTEL MANAGEMENT SYSTEM [" << (role == 1 ? "ADMIN" : "STAFF") << "]\n";
            cout << "=============================================\n";
            cout << " 1. Room Management\n";
            cout << " 2. Booking & Check-In\n";
            cout << " 3. Billing & Room Service\n";
            cout << " 4. Search & Guest Records\n";
            cout << " 5. Reports & Account\n";
            cout << " 0. Save & Exit\n";
            cout << "---------------------------------------------\n";

            try {
                int choice = readInt("Enter choice (0-5): ");
                if (choice == 0) {
                    cout << "All records saved. Goodbye!\n";
                    break;
                }

                if (choice == 1) roomMenu(hotel, role);
                else if (choice == 2) bookingMenu(hotel);
                else if (choice == 3) billingMenu(hotel);
                else if (choice == 4) searchMenu(hotel);
                else if (choice == 5) reportMenu(hotel, role);
                else cout << "[Warning] Please select between 0 and 5.\n";
            } catch (const exception& e) {
                cout << "[Error] " << e.what() << "\n";
            }
        }
    } catch (const exception& e) {
        cerr << "[Fatal Error] " << e.what() << "\n";
    }
    return 0;
}