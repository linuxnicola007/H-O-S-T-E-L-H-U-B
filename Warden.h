#pragma once
#include "Person.h"

// ------------------------------------------------------------
// Warden — derived from Person
// The person who manages a hostel block.
// Each warden is responsible for one block (e.g. "Block-A").
// ------------------------------------------------------------
class Warden : public Person {
private:
    string employeeId;
    string blockAssigned;  // which hostel block they manage
    string contactNumber;

public:
    Warden(const string& name, int age, const string& cnic,
           const string& empId, const string& block, const string& contact)
        : Person(name, age, cnic),
          employeeId(empId), blockAssigned(block), contactNumber(contact) {}

    // --- getters ---
    string getEmployeeId()    const { return employeeId;    }
    string getBlockAssigned() const { return blockAssigned; }
    string getContactNumber() const { return contactNumber; }

    // --- setter ---
    void setBlockAssigned(const string& block) { blockAssigned = block; }

    // Polymorphic display
    void displayInfo() const override {
        cout << "  Name          : " << name          << "\n"
             << "  Employee ID   : " << employeeId    << "\n"
             << "  Block Managed : " << blockAssigned << "\n"
             << "  Contact       : " << contactNumber << "\n"
             << "  Age           : " << age           << "\n"
             << "  CNIC          : " << cnic          << "\n";
    }

    string getRole() const override { return "Warden"; }
};
