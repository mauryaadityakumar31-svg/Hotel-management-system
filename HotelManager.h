#ifndef HOTEL_MANAGER_H
#define HOTEL_MANAGER_H

#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>
#include <stdexcept>
#include "Room.h"

using namespace std;

class HotelManager {
private:
    vector<Room*> rooms;
    vector<Booking> bookings;
    vector<Guest> guests;
    int nextBookingId;

    const string roomsFile = "rooms.txt";
    const string bookingsFile = "bookings.txt";
    const string guestsFile = "guests.txt";

    Room* findRoom(int rNo) const {
        for (Room* r : rooms) {
            if (r->getRoomNumber() == rNo) return r;
        }
        return nullptr;
    }

    Booking* findBooking(int bId) {
        for (size_t i = 0; i < bookings.size(); ++i) {
            if (bookings[i].getId() == bId) return &bookings[i];
        }
        return nullptr;
    }

    Guest* findGuest(const string& phone) {
        for (size_t i = 0; i < guests.size(); ++i) {
            if (guests[i].getPhone() == phone) return &guests[i];
        }
        return nullptr;
    }

    string toLower(string s) const {
        transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return tolower(c); });
        return s;
    }

    void sortRooms() {
        sort(rooms.begin(), rooms.end(), [](const Room* a, const Room* b) {
            return a->getRoomNumber() < b->getRoomNumber();
        });
    }

    void printRoomHeader() const {
        cout << "\n--------------------------------------------------------------------------------\n";
        cout << left << setw(8) << "RoomNo" << setw(11) << "Type" << setw(10) << "Rate/d"
             << setw(8) << "GST" << setw(14) << "Status" << setw(9) << "BookID" << setw(18) << "Guest" << "\n";
        cout << "--------------------------------------------------------------------------------\n";
    }

    void printBookingHeader() const {
        cout << "\n-------------------------------------------------------------------------------------------------\n";
        cout << left << setw(7) << "BookID" << setw(7) << "Room" << setw(17) << "Guest Name"
             << setw(12) << "Phone" << setw(12) << "Check-In" << setw(12) << "Check-Out"
             << setw(7) << "Nights" << setw(12) << "Status" << setw(8) << "Extras" << "\n";
        cout << "-------------------------------------------------------------------------------------------------\n";
    }

    // ==================== FILE PERSISTENCE ====================
    void saveAll() const {
        ofstream rOut(roomsFile);
        for (const Room* r : rooms) {
            rOut << r->getType() << "|" << r->getRoomNumber() << "|"
                 << fixed << setprecision(2) << r->getBasePrice() << "|"
                 << statusToStr(r->getStatus()) << "|" << r->getActiveBookingId() << "|"
                 << r->getCurrentGuest() << "\n";
        }
        rOut.close();

        ofstream bOut(bookingsFile);
        for (const Booking& b : bookings) {
            bOut << b.getId() << "|" << b.getRoomNumber() << "|" << b.getGuestName() << "|"
                 << b.getGuestPhone() << "|" << b.getCheckIn().str() << "|"
                 << b.getCheckOut().str() << "|" << b.getStatus() << "|"
                 << fixed << setprecision(2) << b.getServiceCharges() << "\n";
        }
        bOut.close();

        ofstream gOut(guestsFile);
        for (const Guest& g : guests) {
            gOut << g.getName() << "|" << g.getPhone() << "|" << g.getIdProof() << "|"
                 << g.getTotalStays() << "|" << fixed << setprecision(2) << g.getTotalSpent() << "\n";
        }
        gOut.close();
    }

    void seedSampleData() {
        rooms.push_back(new StandardRoom(101, 1500.0));
        rooms.push_back(new StandardRoom(102, 1800.0));
        rooms.push_back(new DeluxeRoom(201, 3000.0));
        rooms.push_back(new DeluxeRoom(202, 3500.0, RoomStatus::Cleaning));
        rooms.push_back(new SuiteRoom(301, 6000.0));
        sortRooms();

        guests.push_back(Guest("Aarav Sharma", "9876543210", "AADHAAR-1122", 2, 6300.0));
        bookings.push_back(Booking(101, 201, "Aarav Sharma", "9876543210",
                                   Date(20, 12, 2026), Date(23, 12, 2026), "Confirmed", 0.0));
        nextBookingId = 102;
        saveAll();
    }

    void loadAll() {
        ifstream rIn(roomsFile);
        if (!rIn.is_open()) {
            seedSampleData();
            return;
        }
        string line;
        while (getline(rIn, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string type, rNo, price, st, bId, gName;
            if (!getline(ss, type, '|') || !getline(ss, rNo, '|') || !getline(ss, price, '|') ||
                !getline(ss, st, '|') || !getline(ss, bId, '|') || !getline(ss, gName, '|')) continue;
            try {
                if (type == "Standard") rooms.push_back(new StandardRoom(stoi(rNo), stod(price), strToStatus(st), stoi(bId), gName));
                else if (type == "Deluxe") rooms.push_back(new DeluxeRoom(stoi(rNo), stod(price), strToStatus(st), stoi(bId), gName));
                else if (type == "Suite") rooms.push_back(new SuiteRoom(stoi(rNo), stod(price), strToStatus(st), stoi(bId), gName));
            } catch (...) {}
        }
        rIn.close();
        sortRooms();

        ifstream bIn(bookingsFile);
        while (bIn.is_open() && getline(bIn, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string id, rNo, gName, phone, inD, outD, st, ext;
            if (!getline(ss, id, '|') || !getline(ss, rNo, '|') || !getline(ss, gName, '|') ||
                !getline(ss, phone, '|') || !getline(ss, inD, '|') || !getline(ss, outD, '|') ||
                !getline(ss, st, '|') || !getline(ss, ext, '|')) continue;
            try {
                int bid = stoi(id);
                bookings.push_back(Booking(bid, stoi(rNo), gName, phone, Date::parse(inD), Date::parse(outD), st, stod(ext)));
                if (bid >= nextBookingId) nextBookingId = bid + 1;
            } catch (...) {}
        }
        bIn.close();

        ifstream gIn(guestsFile);
        while (gIn.is_open() && getline(gIn, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string name, phone, idProof, stays, spent;
            if (!getline(ss, name, '|') || !getline(ss, phone, '|') || !getline(ss, idProof, '|') ||
                !getline(ss, stays, '|') || !getline(ss, spent, '|')) continue;
            try {
                double sp = stod(spent);
                guests.push_back(Guest(name, phone, idProof, stoi(stays), sp));
                Room::addRevenue(sp);
            } catch (...) {}
        }
        gIn.close();
    }

    bool hasDateConflict(int rNo, const Date& inD, const Date& outD) const {
        for (const Booking& b : bookings) {
            if (b.getRoomNumber() == rNo && b.isActive()) {
                if (Date::overlaps(inD, outD, b.getCheckIn(), b.getCheckOut())) {
                    return true;
                }
            }
        }
        return false;
    }

public:
    HotelManager() : nextBookingId(101) { loadAll(); }

    ~HotelManager() {
        for (Room* r : rooms) delete r;
        rooms.clear();
    }

    // 1. View Rooms & GST Tariff
    void displayRooms() const {
        cout << "\n[GST Slabs] Standard: 5% GST | Deluxe: 12% GST | Suite: 18% GST\n";
        if (rooms.empty()) { cout << "[Info] No rooms found.\n"; return; }
        printRoomHeader();
        for (const Room* r : rooms) cout << *r;
        cout << "--------------------------------------------------------------------------------\n";
    }

    // 2. Add / Delete Room (Admin)
    void addRoom(int type, int rNo, double price) {
        if (findRoom(rNo) != nullptr) throw runtime_error("Room " + to_string(rNo) + " already exists.");
        if (type == 1) rooms.push_back(new StandardRoom(rNo, price));
        else if (type == 2) rooms.push_back(new DeluxeRoom(rNo, price));
        else if (type == 3) rooms.push_back(new SuiteRoom(rNo, price));
        else throw invalid_argument("Invalid room type (1-3).");
        sortRooms();
        saveAll();
    }

    void deleteRoom(int rNo) {
        for (const Booking& b : bookings) {
            if (b.getRoomNumber() == rNo && b.isActive()) {
                throw runtime_error("Cannot delete Room " + to_string(rNo) + ": has active booking.");
            }
        }
        for (size_t i = 0; i < rooms.size(); ++i) {
            if (rooms[i]->getRoomNumber() == rNo) {
                delete rooms[i];
                rooms.erase(rooms.begin() + i);
                saveAll();
                return;
            }
        }
        throw runtime_error("Room " + to_string(rNo) + " not found.");
    }

    // 3. Book Room (Advance or Immediate Check-In with Double-Booking Check)
    int createBooking(int rNo, const string& name, const string& phone, const string& idProof,
                      const Date& inD, const Date& outD, bool immediateCheckIn) {
        Room* r = findRoom(rNo);
        if (r == nullptr) throw runtime_error("Room " + to_string(rNo) + " does not exist.");
        if (r->getStatus() == RoomStatus::Maintenance) {
            throw runtime_error("Room " + to_string(rNo) + " is under Maintenance.");
        }
        int nights = inD.nightsUntil(outD);

        if (hasDateConflict(rNo, inD, outD)) {
            throw runtime_error("Double-Booking Blocked: Room " + to_string(rNo) +
                                " is already booked between " + inD.str() + " and " + outD.str() + ".");
        }

        if (immediateCheckIn && r->getStatus() != RoomStatus::Available) {
            throw runtime_error("Room " + to_string(rNo) + " is currently " + statusToStr(r->getStatus()) +
                                ". Mark it Available in Housekeeping first.");
        }

        Guest* existing = findGuest(phone);
        if (existing != nullptr) {
            if (existing->getTotalStays() > 0) {
                cout << "[Repeat Guest] Welcome back " << existing->getName()
                     << " (Previous Stays: " << existing->getTotalStays() << ")\n";
            }
            existing->setDetails(name, phone, idProof);
        } else {
            Guest g;
            g.setDetails(name, phone, idProof);
            guests.push_back(g);
        }

        int bId = nextBookingId++;
        Booking b(bId, rNo, name, phone, inD, outD, "Confirmed", 0.0);
        if (immediateCheckIn) {
            b.checkInNow();
            r->occupy(bId, name);
        }
        bookings.push_back(b);
        saveAll();

        cout << "[Estimate] " << nights << " night(s) incl. "
             << static_cast<int>(r->getGstRate() * 100) << "% GST = Rs. "
             << fixed << setprecision(2) << r->calculateBill(nights, 0.0) << "\n";
        return bId;
    }

    // 4. Manage Bookings (View / Check-In / Cancel)
    void viewBookings() const {
        if (bookings.empty()) { cout << "\n[Info] No bookings recorded.\n"; return; }
        printBookingHeader();
        for (const Booking& b : bookings) b.display();
        cout << "-------------------------------------------------------------------------------------------------\n";
    }

    void checkInReservation(int bId) {
        Booking* b = findBooking(bId);
        if (b == nullptr) throw runtime_error("Booking ID " + to_string(bId) + " not found.");
        Room* r = findRoom(b->getRoomNumber());
        if (r == nullptr) throw runtime_error("Room not found.");

        r->occupy(bId, b->getGuestName());
        b->checkInNow();
        saveAll();
    }

    void cancelBooking(int bId) {
        Booking* b = findBooking(bId);
        if (b == nullptr) throw runtime_error("Booking ID " + to_string(bId) + " not found.");
        b->cancelNow();
        saveAll();
    }

    // 5. Add Room Service Charge
    void addServiceCharge(int rNo, double amount) {
        Room* r = findRoom(rNo);
        if (r == nullptr || r->getStatus() != RoomStatus::Occupied) {
            throw runtime_error("Room " + to_string(rNo) + " is not currently Occupied.");
        }
        Booking* b = findBooking(r->getActiveBookingId());
        if (b == nullptr) throw runtime_error("Active booking not found.");
        b->addService(amount);
        saveAll();
    }

    // 6. Check-Out & Itemized GST Invoice
    void checkoutRoom(int rNo) {
        Room* r = findRoom(rNo);
        if (r == nullptr || r->getStatus() != RoomStatus::Occupied) {
            throw runtime_error("Room " + to_string(rNo) + " is not currently Occupied.");
        }
        Booking* b = findBooking(r->getActiveBookingId());
        if (b == nullptr) throw runtime_error("Active booking not found.");

        int nights = b->getNights();
        double rent = r->getBasePrice() * nights;
        double extras = b->getServiceCharges();
        double subtotal = rent + extras;
        double gstTotal = subtotal * r->getGstRate();
        double grandTotal = r->calculateBill(nights, extras);

        ostringstream inv;
        inv << "\n================= HOTEL GST INVOICE =================\n";
        inv << "Booking ID   : #" << b->getId() << "\n";
        inv << "Room         : " << r->getRoomNumber() << " (" << r->getType() << ")\n";
        inv << "Guest        : " << b->getGuestName() << " (" << b->getGuestPhone() << ")\n";
        inv << "Stay Dates   : " << b->getCheckIn() << " to " << b->getCheckOut() << " (" << nights << " nights)\n";
        inv << "-----------------------------------------------------\n";
        inv << fixed << setprecision(2);
        inv << "Room Rent    : Rs. " << rent << "\n";
        inv << "Room Service : Rs. " << extras << "\n";
        inv << "Subtotal     : Rs. " << subtotal << "\n";
        double halfGst = (r->getGstRate() * 100.0) / 2.0;
        inv << "CGST (" << halfGst << "%)  : Rs. " << (gstTotal / 2.0) << "\n";
        inv << "SGST (" << halfGst << "%)  : Rs. " << (gstTotal / 2.0) << "\n";
        inv << "-----------------------------------------------------\n";
        inv << "TOTAL PAID   : Rs. " << grandTotal << "\n";
        inv << "=====================================================\n";

        cout << inv.str();

        ofstream invFile("invoice_" + to_string(b->getId()) + ".txt");
        if (invFile.is_open()) {
            invFile << inv.str();
            invFile.close();
            cout << "[Saved] Invoice exported to invoice_" << b->getId() << ".txt\n";
        }

        b->checkOutNow();
        r->releaseToCleaning();
        Room::addRevenue(grandTotal);

        Guest* g = findGuest(b->getGuestPhone());
        if (g != nullptr) g->addCompletedStay(grandTotal);

        saveAll();
    }

    // 7. Housekeeping Update
    void updateHousekeeping(int rNo, int choice) {
        Room* r = findRoom(rNo);
        if (r == nullptr) throw runtime_error("Room " + to_string(rNo) + " not found.");
        if (choice == 1) r->setStatus(RoomStatus::Available);
        else if (choice == 2) r->setStatus(RoomStatus::Maintenance);
        else throw invalid_argument("Select 1 (Available/Clean) or 2 (Maintenance).");
        saveAll();
    }

    // 8. Overloaded Search + Guest History
    void search(int rNo) const {
        Room* r = findRoom(rNo);
        if (r == nullptr) { cout << "\n[Info] Room " << rNo << " not found.\n"; return; }
        printRoomHeader();
        cout << *r;
        cout << "--------------------------------------------------------------------------------\n";
    }

    void search(const string& nameQuery) const {
        string q = toLower(nameQuery);
        bool found = false;
        for (const Booking& b : bookings) {
            if (toLower(b.getGuestName()).find(q) != string::npos || b.getGuestPhone().find(q) != string::npos) {
                if (!found) printBookingHeader();
                b.display();
                found = true;
            }
        }
        if (!found) cout << "\n[Info] No booking found matching \"" << nameQuery << "\".\n";
        else cout << "-------------------------------------------------------------------------------------------------\n";
    }

    void showGuestHistory() const {
        if (guests.empty()) { cout << "\n[Info] No guest records yet.\n"; return; }
        cout << "\n-----------------------------------------------------------------------\n";
        cout << left << setw(18) << "Guest Name" << setw(13) << "Phone"
             << setw(15) << "ID Proof" << setw(8) << "Stays" << setw(12) << "Total Spent" << "\n";
        cout << "-----------------------------------------------------------------------\n";
        for (const Guest& g : guests) {
            cout << left << setw(18) << g.getName() << setw(13) << g.getPhone()
                 << setw(15) << g.getIdProof() << setw(8) << g.getTotalStays()
                 << setw(12) << fixed << setprecision(2) << g.getTotalSpent() << "\n";
        }
        cout << "-----------------------------------------------------------------------\n";
    }

    // 9. Summary Report
    void showSummaryReport() const {
        int avail = 0, occ = 0, clean = 0, maint = 0;
        for (const Room* r : rooms) {
            if (r->getStatus() == RoomStatus::Available) avail++;
            else if (r->getStatus() == RoomStatus::Occupied) occ++;
            else if (r->getStatus() == RoomStatus::Cleaning) clean++;
            else maint++;
        }
        int total = static_cast<int>(rooms.size());
        double occRate = (total > 0) ? (occ * 100.0 / total) : 0.0;

        cout << "\n================ HOTEL SUMMARY REPORT ================\n";
        cout << "Total Rooms    : " << Room::getTotalRooms()
             << " (Avail: " << avail << ", Occ: " << occ << ", Clean: " << clean << ", Maint: " << maint << ")\n";
        cout << "Occupancy Rate : " << fixed << setprecision(2) << occRate << "%\n";
        cout << "Total Guests   : " << guests.size() << "\n";
        cout << "Total Revenue  : Rs. " << fixed << setprecision(2) << Room::getTotalRevenue() << "\n";
        cout << "======================================================\n";
    }
};

#endif