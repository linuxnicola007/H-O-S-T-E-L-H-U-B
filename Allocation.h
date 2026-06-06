#pragma once
#include <string>
#include <iostream>

using namespace std;

// ------------------------------------------------------------
// Allocation — the relationship record
// Ties one student to one room for a specific date range.
// Think of it as the "receipt" of a bed assignment.
// ------------------------------------------------------------
class Allocation {
private:
    int    allocationId;
    string studentRollNo;
    string roomNumber;
    string checkInDate;
    string checkOutDate;
    bool   isActive;       // false once the student has vacated

public:
    Allocation(int id, const string& rollNo,
               const string& roomNo, const string& checkIn)
        : allocationId(id), studentRollNo(rollNo),
          roomNumber(roomNo), checkInDate(checkIn),
          checkOutDate("—"), isActive(true) {}

    // --- getters ---
    int    getId()            const { return allocationId;  }
    string getStudentRollNo() const { return studentRollNo; }
    string getRoomNumber()    const { return roomNumber;    }
    string getCheckInDate()   const { return checkInDate;   }
    string getCheckOutDate()  const { return checkOutDate;  }
    bool   getIsActive()      const { return isActive;      }

    // Mark this allocation as closed (student has left)
    void closeAllocation(const string& checkOut) {
        checkOutDate = checkOut;
        isActive     = false;
    }

    void displayInfo() const {
        cout << "  Allocation ID : " << allocationId  << "\n"
             << "  Student Roll  : " << studentRollNo << "\n"
             << "  Room No       : " << roomNumber    << "\n"
             << "  Check-In      : " << checkInDate   << "\n"
             << "  Check-Out     : " << checkOutDate  << "\n"
             << "  Status        : " << (isActive ? "Active" : "Closed") << "\n";
    }
};
