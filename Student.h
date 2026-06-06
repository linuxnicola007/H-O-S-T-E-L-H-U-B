#pragma once
#include "Person.h"

// ------------------------------------------------------------
// Student — derived from Person
// Adds a roll number, department, and gender.
// Gender matters because we enforce block-separation policy.
// ------------------------------------------------------------
class Student : public Person {
private:
    string rollNo;
    string department;
    string gender;      // "Male" or "Female"
    bool   isAllocated; // has this student been given a bed yet?

public:
    Student(const string& name, int age, const string& cnic,
            const string& rollNo, const string& dept, const string& gender)
        : Person(name, age, cnic),
          rollNo(rollNo), department(dept),
          gender(gender), isAllocated(false) {}

    // --- getters ---
    string getRollNo()     const { return rollNo;      }
    string getDepartment() const { return department;  }
    string getGender()     const { return gender;      }
    bool   getAllocated()  const { return isAllocated; }

    // --- setters ---
    void setAllocated(bool status) { isAllocated = status; }

    // Polymorphic display — overrides Person's pure virtual
    void displayInfo() const override {
        cout << "  Name       : " << name       << "\n"
             << "  Roll No    : " << rollNo     << "\n"
             << "  Department : " << department << "\n"
             << "  Gender     : " << gender     << "\n"
             << "  Age        : " << age        << "\n"
             << "  CNIC       : " << cnic       << "\n"
             << "  Allocated  : " << (isAllocated ? "Yes" : "No") << "\n";
    }

    string getRole() const override { return "Student"; }
};
