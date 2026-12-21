#ifndef ROOM_H
#define ROOM_H

#include <iostream>
#include <iomanip>
#include <string>
#include <stdexcept>
#include <algorithm>
#include <cctype>
#include <cstdio>

using namespace std;

// ==================== DATE CLASS (Operator Overloading) ====================
class Date {
private:
    int day, month, year;

    static bool isLeap(int y) {
        return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    }

    static int daysInMonth(int m, int y) {
        static const int d[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        return (m == 2 && isLeap(y)) ? 29 : d[m];
    }

    long toDays() const {
        int y = year, m = month;
        if (m <= 2) { y--; m += 12; }
        return 365L * y + y / 4 - y / 100 + y / 400 + (153 * m - 457) / 5 + day - 306;
    }

public:
    Date() : day(1), month(1), year(2026) {}

    Date(int d, int m, int y) : day(d), month(m), year(y) {
        if (y < 2024 || y > 2050 || m < 1 || m > 12 || d < 1 || d > daysInMonth(m, y)) {
            throw invalid_argument("Invalid date. Use valid DD-MM-YYYY (e.g., 20-12-2026).");
        }
    }

    static Date parse(const string& s) {
        if (s.length() != 10 || (s[2] != '-' && s[2] != '/') || (s[5] != '-' && s[5] != '/')) {
            throw invalid_argument("Format must be DD-MM-YYYY (e.g., 20-12-2026).");
        }
        for (size_t i = 0; i < s.length(); ++i) {
            if (i != 2 && i != 5 && !isdigit(static_cast<unsigned char>(s[i]))) {
                throw invalid_argument("Date must contain valid digits.");
            }
        }
        return Date(stoi(s.substr(0, 2)), stoi(s.substr(3, 2)), stoi(s.substr(6, 4)));
    }

    string str() const {
        char buf[16];
        snprintf(buf, sizeof(buf), "%02d-%02d-%04d", day, month, year);
        return string(buf);
    }

    int nightsUntil(const Date& out) const {
        long diff = out.toDays() - this->toDays();
        if (diff <= 0) {
            throw invalid_argument("Check-out date must be after check-in date.");
        }
        return static_cast<int>(diff);
    }

    static bool overlaps(const Date& s1, const Date& e1, const Date& s2, const Date& e2) {
        return (s1 < e2) && (s2 < e1);
    }

    bool operator==(const Date& o) const { return year == o.year && month == o.month && day == o.day; }
    bool operator<(const Date& o) const {
        if (year != o.year) return year < o.year;
        if (month != o.month) return month < o.month;
        return day < o.day;
    }
    friend ostream& operator<<(ostream& os, const Date& d) { return os << d.str(); }
};

// ==================== ROOM HOUSEKEEPING STATUS ====================
enum class RoomStatus { Available, Occupied, Cleaning, Maintenance };

inline string statusToStr(RoomStatus s) {
    if (s == RoomStatus::Occupied)    return "Occupied";
    if (s == RoomStatus::Cleaning)    return "Cleaning";
    if (s == RoomStatus::Maintenance) return "Maintenance";
    return "Available";
}

inline RoomStatus strToStatus(const string& s) {
    if (s == "Occupied")    return RoomStatus::Occupied;
    if (s == "Cleaning")    return RoomStatus::Cleaning;
    if (s == "Maintenance") return RoomStatus::Maintenance;
    return RoomStatus::Available;
}

// ==================== GUEST PROFILE (Composition & Repeat History) ====================
class Guest {
private:
    string name;
    string phone;
    string idProof;
    int totalStays;
    double totalSpent;

public:
    Guest(const string& n = "None", const string& p = "None", const string& id = "None",
          int stays = 0, double spent = 0.0)
        : name(n), phone(p), idProof(id), totalStays(stays), totalSpent(spent) {}

    void setDetails(const string& n, const string& p, const string& id) {
        if (n.empty() || id.empty()) {
            throw invalid_argument("Guest name and ID proof cannot be empty.");
        }
        if (n.find('|') != string::npos || id.find('|') != string::npos) {
            throw invalid_argument("Fields cannot contain '|' character.");
        }
        if (p.length() != 10 || !all_of(p.begin(), p.end(), [](unsigned char c) { return isdigit(c); })) {
            throw invalid_argument("Phone number must be 10 digits.");
        }
        name = n;
        phone = p;
        idProof = id;
    }

    void addCompletedStay(double amount) {
        totalStays++;
        totalSpent += amount;
    }

    string getName() const { return name; }
    string getPhone() const { return phone; }
    string getIdProof() const { return idProof; }
    int getTotalStays() const { return totalStays; }
    double getTotalSpent() const { return totalSpent; }
};

// ==================== BOOKING RECORD ====================
class Booking {
private:
    int bookingId;
    int roomNumber;
    string guestName;
    string guestPhone;
    Date checkIn;
    Date checkOut;
    string status; // "Confirmed", "CheckedIn", "CheckedOut", "Cancelled"
    double serviceCharges;

public:
    Booking(int id, int rNo, const string& gName, const string& gPhone,
            const Date& inD, const Date& outD, const string& st = "Confirmed", double extras = 0.0)
        : bookingId(id), roomNumber(rNo), guestName(gName), guestPhone(gPhone),
          checkIn(inD), checkOut(outD), status(st), serviceCharges(extras) {
        inD.nightsUntil(outD);
    }

    int getId() const { return bookingId; }
    int getRoomNumber() const { return roomNumber; }
    string getGuestName() const { return guestName; }
    string getGuestPhone() const { return guestPhone; }
    Date getCheckIn() const { return checkIn; }
    Date getCheckOut() const { return checkOut; }
    string getStatus() const { return status; }
    double getServiceCharges() const { return serviceCharges; }
    int getNights() const { return checkIn.nightsUntil(checkOut); }

    bool isActive() const { return status == "Confirmed" || status == "CheckedIn"; }

    void checkInNow() {
        if (status != "Confirmed") throw runtime_error("Only Confirmed bookings can be checked in.");
        status = "CheckedIn";
    }

    void checkOutNow() {
        if (status != "CheckedIn") throw runtime_error("Booking is not Checked-In.");
        status = "CheckedOut";
    }

    void cancelNow() {
        if (status != "Confirmed") throw runtime_error("Only upcoming Confirmed bookings can be cancelled.");
        status = "Cancelled";
    }

    void addService(double amt) {
        if (status != "CheckedIn") throw runtime_error("Guest must be Checked-In to add room service.");
        if (amt <= 0) throw invalid_argument("Amount must be greater than zero.");
        serviceCharges += amt;
    }

    void display() const {
        cout << left
             << setw(7)  << bookingId
             << setw(7)  << roomNumber
             << setw(17) << guestName
             << setw(12) << guestPhone
             << setw(12) << checkIn.str()
             << setw(12) << checkOut.str()
             << setw(7)  << getNights()
             << setw(12) << status
             << setw(8)  << fixed << setprecision(2) << serviceCharges << "\n";
    }
};

// ==================== ABSTRACT BASE CLASS: ROOM ====================
class Room {
protected:
    int roomNumber;
    double basePrice;
    RoomStatus status;
    int activeBookingId;
    string currentGuest;

    static int totalRooms;
    static double totalRevenue;

public:
    Room(int rNo, double price, RoomStatus st = RoomStatus::Available,
         int bId = 0, const string& gName = "None")
        : roomNumber(rNo), basePrice(price), status(st), activeBookingId(bId), currentGuest(gName) {
        if (rNo <= 0 || price <= 0) {
            throw invalid_argument("Room number and price must be positive.");
        }
        totalRooms++;
    }

    virtual ~Room() {
        if (totalRooms > 0) totalRooms--;
    }

    static int getTotalRooms() { return totalRooms; }
    static double getTotalRevenue() { return totalRevenue; }
    static void addRevenue(double amt) { if (amt > 0) totalRevenue += amt; }

    // Pure Virtual Functions (Abstraction)
    virtual string getType() const = 0;
    virtual double getGstRate() const = 0;
    virtual double calculateBill(int nights, double serviceCharges) const = 0;

    // Virtual Display (Polymorphism)
    virtual void display() const {
        cout << left
             << setw(8)  << roomNumber
             << setw(11) << getType()
             << setw(10) << fixed << setprecision(2) << basePrice
             << setw(8)  << (to_string(static_cast<int>(getGstRate() * 100)) + "%")
             << setw(14) << statusToStr(status)
             << setw(9)  << (activeBookingId > 0 ? to_string(activeBookingId) : "-")
             << setw(18) << currentGuest << "\n";
    }

    friend ostream& operator<<(ostream& os, const Room& r) {
        r.display();
        return os;
    }

    void occupy(int bId, const string& gName) {
        if (status != RoomStatus::Available) {
            throw runtime_error("Room " + to_string(roomNumber) + " is currently " + statusToStr(status) + ".");
        }
        status = RoomStatus::Occupied;
        activeBookingId = bId;
        currentGuest = gName;
    }

    void releaseToCleaning() {
        status = RoomStatus::Cleaning;
        activeBookingId = 0;
        currentGuest = "None";
    }

    void setStatus(RoomStatus newSt) {
        if (status == RoomStatus::Occupied) {
            throw runtime_error("Cannot change status while room is Occupied.");
        }
        status = newSt;
    }

    int getRoomNumber() const { return roomNumber; }
    double getBasePrice() const { return basePrice; }
    RoomStatus getStatus() const { return status; }
    int getActiveBookingId() const { return activeBookingId; }
    string getCurrentGuest() const { return currentGuest; }
};

int Room::totalRooms = 0;
double Room::totalRevenue = 0.0;

// ==================== DERIVED ROOM CLASSES ====================
class StandardRoom : public Room {
public:
    StandardRoom(int rNo, double price, RoomStatus st = RoomStatus::Available,
                 int bId = 0, const string& g = "None")
        : Room(rNo, price, st, bId, g) {}

    string getType() const override { return "Standard"; }
    double getGstRate() const override { return 0.05; } // 5% GST
    double calculateBill(int nights, double extras) const override {
        double sub = (basePrice * nights) + extras;
        return sub + (sub * getGstRate());
    }
};

class DeluxeRoom : public Room {
public:
    DeluxeRoom(int rNo, double price, RoomStatus st = RoomStatus::Available,
               int bId = 0, const string& g = "None")
        : Room(rNo, price, st, bId, g) {}

    string getType() const override { return "Deluxe"; }
    double getGstRate() const override { return 0.12; } // 12% GST
    double calculateBill(int nights, double extras) const override {
        double sub = (basePrice * nights) + extras;
        return sub + (sub * getGstRate());
    }
};

class SuiteRoom : public Room {
public:
    SuiteRoom(int rNo, double price, RoomStatus st = RoomStatus::Available,
              int bId = 0, const string& g = "None")
        : Room(rNo, price, st, bId, g) {}

    string getType() const override { return "Suite"; }
    double getGstRate() const override { return 0.18; } // 18% GST
    double calculateBill(int nights, double extras) const override {
        double sub = (basePrice * nights) + extras;
        return sub + (sub * getGstRate());
    }
};

#endif