#pragma once
#include <vector>
#include <algorithm>
#include <sstream>
#include <iomanip>
#include <ctime>
#include "Student.h"
#include "Warden.h"
#include "Room.h"
#include "Allocation.h"

using namespace std;

// ------------------------------------------------------------
// HostelManager — the central controller (Facade pattern)
// All the heavy lifting lives here: adding rooms, registering
// students, allocating beds, deallocating, searching, and
// printing reports.  The main menu just calls into this class.
// ------------------------------------------------------------
class HostelManager {
private:
    vector<Student>    students;
    vector<Warden>     wardens;
    vector<Room>       rooms;
    vector<Allocation> allocations;
    int                nextAllocationId;

    // ---- small helpers (private, nobody needs these outside) ----

    // Returns today's date as a readable string
    string getTodayDate() const {
        time_t now = time(nullptr);
        char buf[20];
        strftime(buf, sizeof(buf), "%Y-%m-%d", localtime(&now));
        return string(buf);
    }

    // Print a divider line — keeps output tidy
    void line(char ch = '-', int len = 52) const {
        cout << string(len, ch) << "\n";
    }

    // Find a student by roll number; returns nullptr if not found
    Student* findStudent(const string& rollNo) {
        for (auto& s : students)
            if (s.getRollNo() == rollNo) return &s;
        return nullptr;
    }

    // Find a room by room number; returns nullptr if not found
    Room* findRoom(const string& roomNo) {
        for (auto& r : rooms)
            if (r.getRoomNumber() == roomNo) return &r;
        return nullptr;
    }

    // Check if a roll number is already registered
    bool studentExists(const string& rollNo) const {
        for (const auto& s : students)
            if (s.getRollNo() == rollNo) return true;
        return false;
    }

    // Check if a room number already exists
    bool roomExists(const string& roomNo) const {
        for (const auto& r : rooms)
            if (r.getRoomNumber() == roomNo) return true;
        return false;
    }

public:
    HostelManager() : nextAllocationId(1001) {
        // Seed some demo data so the system feels alive right away
        seedDemoData();
    }

    // -------------------------------------------------------
    // Demo seed — gives the system realistic starting data
    // -------------------------------------------------------
    void seedDemoData() {
        // Rooms — two male blocks, two female blocks
        rooms.emplace_back("M-101", "Block-A", "Male",   4);
        rooms.emplace_back("M-102", "Block-A", "Male",   3);
        rooms.emplace_back("M-201", "Block-B", "Male",   4);
        rooms.emplace_back("F-101", "Block-C", "Female", 4);
        rooms.emplace_back("F-102", "Block-C", "Female", 3);

        // Wardens
        wardens.emplace_back("Mr. Tariq Mehmood", 45, "42101-1234567-1",
                              "W-001", "Block-A", "0300-1234567");
        wardens.emplace_back("Ms. Ayesha Noor",   38, "42101-9876543-2",
                              "W-002", "Block-C", "0311-9876543");

        // A couple of pre-registered students
        students.emplace_back("Ali Hassan",    20, "42101-1111111-1",
                               "AI-2023-001", "Artificial Intelligence", "Male");
        students.emplace_back("Fatima Malik",  21, "42101-2222222-2",
                               "AI-2023-002", "Artificial Intelligence", "Female");
    }

    // =======================================================
    //  STUDENT MANAGEMENT
    // =======================================================

    void registerStudent() {
        string name, cnic, rollNo, dept, gender;
        int age;

        line('=');
        cout << "        REGISTER NEW STUDENT\n";
        line('=');

        cout << "  Full Name      : "; cin.ignore(); getline(cin, name);
        cout << "  Age            : "; cin >> age;
        cout << "  CNIC           : "; cin >> cnic;
        cout << "  Roll Number    : "; cin >> rollNo;

        // Don't allow duplicates
        if (studentExists(rollNo)) {
            cout << "\n  [!] A student with roll no '" << rollNo << "' already exists.\n";
            return;
        }

        cout << "  Department     : "; cin.ignore(); getline(cin, dept);
        cout << "  Gender (Male/Female): "; cin >> gender;

        // Normalise gender input
        if (gender == "male" || gender == "m" || gender == "M") gender = "Male";
        if (gender == "female" || gender == "f" || gender == "F") gender = "Female";

        students.emplace_back(name, age, cnic, rollNo, dept, gender);
        cout << "\n  [+] Student registered successfully!\n";
    }

    void viewAllStudents() const {
        line('=');
        cout << "        ALL REGISTERED STUDENTS (" << students.size() << ")\n";
        line('=');

        if (students.empty()) {
            cout << "  No students registered yet.\n";
            return;
        }

        int i = 1;
        for (const auto& s : students) {
            cout << "\n  Student #" << i++ << "\n";
            line();
            s.displayInfo();
        }
    }

    void searchStudent() {
        string rollNo;
        cout << "\n  Enter Roll No to search: "; cin >> rollNo;

        Student* s = findStudent(rollNo);
        if (!s) {
            cout << "  [!] Student not found.\n";
            return;
        }

        line('=');
        cout << "        STUDENT FOUND\n";
        line('=');
        s->displayInfo();
    }

    // =======================================================
    //  ROOM MANAGEMENT
    // =======================================================

    void addRoom() {
        string roomNo, block, gender;
        int capacity;

        line('=');
        cout << "        ADD NEW ROOM\n";
        line('=');

        cout << "  Room Number        : "; cin >> roomNo;

        if (roomExists(roomNo)) {
            cout << "\n  [!] Room '" << roomNo << "' already exists.\n";
            return;
        }

        cout << "  Block Name         : "; cin >> block;
        cout << "  Gender Policy      : "; cin >> gender;
        cout << "  Total Beds         : "; cin >> capacity;

        if (gender == "male"   || gender == "m") gender = "Male";
        if (gender == "female" || gender == "f") gender = "Female";

        rooms.emplace_back(roomNo, block, gender, capacity);
        cout << "\n  [+] Room added successfully!\n";
    }

    void viewAllRooms() const {
        line('=');
        cout << "        ALL ROOMS (" << rooms.size() << ")\n";
        line('=');

        if (rooms.empty()) {
            cout << "  No rooms in the system yet.\n";
            return;
        }

        int i = 1;
        for (const auto& r : rooms) {
            cout << "\n  Room #" << i++ << "\n";
            line();
            r.displayInfo();
        }
    }

    void viewAvailableRooms() const {
        line('=');
        cout << "        AVAILABLE ROOMS\n";
        line('=');

        bool found = false;
        for (const auto& r : rooms) {
            if (r.isAvailable()) {
                r.displayInfo();
                line();
                found = true;
            }
        }
        if (!found)
            cout << "  No available rooms at the moment.\n";
    }

    // =======================================================
    //  ALLOCATION (the core OOP feature of HostelHub)
    // =======================================================

    void allocateRoom() {
        string rollNo, roomNo;

        line('=');
        cout << "        ALLOCATE BED TO STUDENT\n";
        line('=');

        cout << "  Student Roll No : "; cin >> rollNo;
        Student* student = findStudent(rollNo);
        if (!student) {
            cout << "  [!] Student not found. Please register first.\n";
            return;
        }

        if (student->getAllocated()) {
            cout << "  [!] This student already has a bed allocated.\n";
            return;
        }

        cout << "  Room Number     : "; cin >> roomNo;
        Room* room = findRoom(roomNo);
        if (!room) {
            cout << "  [!] Room not found.\n";
            return;
        }

        // --- GENDER POLICY ENFORCEMENT ---
        // This is the key policy check: male students can only go
        // into male-designated rooms and vice versa.
        if (room->getGenderPolicy() != student->getGender()) {
            cout << "  [!] POLICY VIOLATION: Cannot assign a "
                 << student->getGender()
                 << " student to a " << room->getGenderPolicy()
                 << " block room.\n";
            return;
        }

        if (!room->isAvailable()) {
            cout << "  [!] Room is full. Please choose another room.\n";
            return;
        }

        // Everything checks out — make the allocation
        room->occupyBed();
        student->setAllocated(true);

        allocations.emplace_back(nextAllocationId++, rollNo,
                                  roomNo, getTodayDate());

        cout << "\n  [+] Bed allocated!\n";
        cout << "  Allocation ID  : " << (nextAllocationId - 1) << "\n";
        cout << "  Student        : " << student->getName() << "\n";
        cout << "  Room           : " << roomNo << " (" << room->getBlockName() << ")\n";
        cout << "  Check-In Date  : " << getTodayDate() << "\n";
    }

    void deallocateRoom() {
        string rollNo;

        line('=');
        cout << "        DEALLOCATE BED (CHECK-OUT)\n";
        line('=');

        cout << "  Student Roll No : "; cin >> rollNo;
        Student* student = findStudent(rollNo);

        if (!student) {
            cout << "  [!] Student not found.\n";
            return;
        }

        if (!student->getAllocated()) {
            cout << "  [!] This student has no active allocation.\n";
            return;
        }

        // Find the active allocation for this student
        for (auto& alloc : allocations) {
            if (alloc.getStudentRollNo() == rollNo && alloc.getIsActive()) {
                // Free up the bed
                Room* room = findRoom(alloc.getRoomNumber());
                if (room) room->vacateBed();

                alloc.closeAllocation(getTodayDate());
                student->setAllocated(false);

                cout << "\n  [+] Student checked out successfully.\n";
                cout << "  Room " << alloc.getRoomNumber()
                     << " now has one more free bed.\n";
                return;
            }
        }

        cout << "  [!] Could not find an active allocation record.\n";
    }

    // =======================================================
    //  REPORTS
    // =======================================================

    void viewAllAllocations() const {
        line('=');
        cout << "        ALL ALLOCATION RECORDS (" << allocations.size() << ")\n";
        line('=');

        if (allocations.empty()) {
            cout << "  No allocations have been made yet.\n";
            return;
        }

        for (const auto& a : allocations) {
            a.displayInfo();
            line();
        }
    }

    void viewActiveAllocations() const {
        line('=');
        cout << "        CURRENTLY ACTIVE ALLOCATIONS\n";
        line('=');

        bool found = false;
        for (const auto& a : allocations) {
            if (a.getIsActive()) {
                a.displayInfo();
                line();
                found = true;
            }
        }
        if (!found)
            cout << "  No active allocations right now.\n";
    }

    void viewOccupancyReport() const {
        line('=');
        cout << "        OCCUPANCY REPORT\n";
        line('=');

        int totalBeds = 0, totalOccupied = 0;

        for (const auto& r : rooms) {
            totalBeds    += r.getTotalBeds();
            totalOccupied += r.getOccupiedBeds();

            cout << "  " << left << setw(8) << r.getRoomNumber()
                 << " | " << setw(8) << r.getBlockName()
                 << " | " << setw(7) << r.getGenderPolicy()
                 << " | Occupied: " << r.getOccupiedBeds()
                 << "/" << r.getTotalBeds()
                 << " | " << (r.isAvailable() ? "OPEN" : "FULL")
                 << "\n";
        }

        line();
        cout << "  Total Beds     : " << totalBeds    << "\n"
             << "  Occupied       : " << totalOccupied << "\n"
             << "  Available      : " << (totalBeds - totalOccupied) << "\n";

        if (totalBeds > 0) {
            double pct = (double)totalOccupied / totalBeds * 100.0;
            cout << fixed << setprecision(1);
            cout << "  Occupancy Rate : " << pct << "%\n";
        }
    }

    void viewWardens() const {
        line('=');
        cout << "        WARDEN DETAILS (" << wardens.size() << ")\n";
        line('=');

        if (wardens.empty()) {
            cout << "  No wardens registered.\n";
            return;
        }

        int i = 1;
        for (const auto& w : wardens) {
            cout << "\n  Warden #" << i++ << "\n";
            line();
            w.displayInfo();
        }
    }
};
