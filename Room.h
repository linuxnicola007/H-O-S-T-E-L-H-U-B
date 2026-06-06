#pragma once
#include <string>
#include <iostream>

using namespace std;

// ------------------------------------------------------------
// Room — represents a single hostel room
// Tracks its capacity, how many beds are taken, which block
// it belongs to, and its gender policy (Male/Female block).
// ------------------------------------------------------------
class Room {
private:
    string roomNumber;
    string blockName;
    string genderPolicy;   // "Male" or "Female" — enforced on allocation
    int    totalBeds;
    int    occupiedBeds;

public:
    Room(const string& roomNo, const string& block,
         const string& gender, int capacity)
        : roomNumber(roomNo), blockName(block),
          genderPolicy(gender), totalBeds(capacity), occupiedBeds(0) {}

    // --- getters ---
    string getRoomNumber()   const { return roomNumber;   }
    string getBlockName()    const { return blockName;    }
    string getGenderPolicy() const { return genderPolicy; }
    int    getTotalBeds()    const { return totalBeds;    }
    int    getOccupiedBeds() const { return occupiedBeds; }
    int    getAvailableBeds()const { return totalBeds - occupiedBeds; }

    // A room is available if it has at least one free bed
    bool isAvailable() const { return occupiedBeds < totalBeds; }

    // Called when a student is assigned here
    bool occupyBed() {
        if (!isAvailable()) return false;
        occupiedBeds++;
        return true;
    }

    // Called when a student checks out
    bool vacateBed() {
        if (occupiedBeds == 0) return false;
        occupiedBeds--;
        return true;
    }

    void displayInfo() const {
        cout << "  Room No      : " << roomNumber              << "\n"
             << "  Block        : " << blockName               << "\n"
             << "  Gender Block : " << genderPolicy            << "\n"
             << "  Total Beds   : " << totalBeds               << "\n"
             << "  Occupied     : " << occupiedBeds            << "\n"
             << "  Available    : " << getAvailableBeds()       << "\n"
             << "  Status       : " << (isAvailable() ? "Open" : "Full") << "\n";
    }
};
