#include <iostream>
#include <limits>
#include "HostelManager.h"
using namespace std;

// Forward declarations of menu helpers
void showBanner();
void showMainMenu();
void showStudentMenu(HostelManager& mgr);
void showRoomMenu(HostelManager& mgr);
void showAllocationMenu(HostelManager& mgr);
void showReportMenu(HostelManager& mgr);
void clearScreen();
void pauseScreen();
// Entry point
int main() {
    HostelManager mgr;   // creates the system; demo data is seeded inside
    int choice;
    showBanner();
    // At startup cin buffer is clean, so just wait for Enter directly
    cout << "  Press Enter to continue...";
    cin.get();
    do {
        clearScreen();
        showMainMenu();
        cout << "  Enter choice: ";
        cin  >> choice;

        // Guard against bad input (letters etc.)
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = -1;
        }
        switch (choice) {
            case 1: showStudentMenu(mgr);    break;
            case 2: showRoomMenu(mgr);       break;
            case 3: showAllocationMenu(mgr); break;
            case 4: showReportMenu(mgr);     break;
            case 0:
                cout << "\n  Goodbye! Thank you for using HostelHub.\n\n";
                break;
            default:
                cout << "\n  [!] Invalid option. Try again.\n";
                pauseScreen();
        }

    } while (choice != 0);
    return 0;
}
void showBanner() {
    clearScreen();
    cout << "\n";
    cout << "  |--------------------------------------------------|\n";
    cout << "  |            H O S T E L   H U B                   |\n";
    cout << "  |   Automated Room Allocation System               |\n";
    cout << "  |                                                  |\n";
    cout << "  |  BS CYBER SECURITY           |  2025-2026        |\n";
    cout << "  |  IMAD KHAN  | AHMAD ALI                          |\n";
    cout << "  |--------------------------------------------------|\n";
    cout << "\n  Demo data has been loaded. System is ready.\n\n";
}

void showMainMenu() {
    cout << "\n";
    cout << "                               \n";
    cout << "         MAIN  MENU            \n";
    cout << "                               \n";
    cout << "     1. Student Management     \n";
    cout << "     2. Room Management        \n";
    cout << "     3. Allocations            \n";
    cout << "     4. Reports                \n";
    cout << "     0. Exit                   \n";
    cout << "                               \n\n";
}

// Student sub-menu
void showStudentMenu(HostelManager& mgr) {
    int choice;
    do {
        clearScreen();
        cout << "\n  ---- STUDENT MANAGEMENT ----\n"
             << "  1. Register New Student\n"
             << "  2. View All Students\n"
             << "  3. Search Student\n"
             << "  0. Back to Main Menu\n\n"
             << "  Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: mgr.registerStudent();  pauseScreen(); break;
            case 2: mgr.viewAllStudents();  pauseScreen(); break;
            case 3: mgr.searchStudent();    pauseScreen(); break;
            case 0: break;
            default:
                cout << "  [!] Invalid option.\n";
                pauseScreen();
        }
    } while (choice != 0);
}
// Room sub-menu
void showRoomMenu(HostelManager& mgr) {
    int choice;
    do {
        clearScreen();
        cout << "\n  ---- ROOM MANAGEMENT ----\n"
             << "  1. Add New Room\n"
             << "  2. View All Rooms\n"
             << "  3. View Available Rooms\n"
             << "  0. Back to Main Menu\n\n"
             << "  Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: mgr.addRoom();              pauseScreen(); break;
            case 2: mgr.viewAllRooms();         pauseScreen(); break;
            case 3: mgr.viewAvailableRooms();   pauseScreen(); break;
            case 0: break;
            default:
                cout << "  [!] Invalid option.\n";
                pauseScreen();
        }
    } while (choice != 0);
}
// Allocation sub-menu
void showAllocationMenu(HostelManager& mgr) {
    int choice;
    do {
        clearScreen();
        cout << "\n  ---- ALLOCATIONS ----\n"
             << "  1. Allocate Bed to Student\n"
             << "  2. Deallocate / Check-Out Student\n"
             << "  3. View All Allocations\n"
             << "  4. View Active Allocations\n"
             << "  0. Back to Main Menu\n\n"
             << "  Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: mgr.allocateRoom();           pauseScreen(); break;
            case 2: mgr.deallocateRoom();         pauseScreen(); break;
            case 3: mgr.viewAllAllocations();     pauseScreen(); break;
            case 4: mgr.viewActiveAllocations();  pauseScreen(); break;
            case 0: break;
            default:
                cout << "  [!] Invalid option.\n";
                pauseScreen();
        }
    } while (choice != 0);
}
// Reports sub-menu
void showReportMenu(HostelManager& mgr) {
    int choice;
    do {
        clearScreen();
        cout << "\n  ---- REPORTS ----\n"
             << "  1. Occupancy Report\n"
             << "  2. Warden Details\n"
             << "  0. Back to Main Menu\n\n"
             << "  Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: mgr.viewOccupancyReport(); pauseScreen(); break;
            case 2: mgr.viewWardens();         pauseScreen(); break;
            case 0: break;
            default:
                cout << "  [!] Invalid option.\n";
                pauseScreen();
        }
    } while (choice != 0);
}
// Utility helpers
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}
void pauseScreen() {
    // Flush any leftover newline from a previous cin >> , then wait for Enter
    cout << "\n  Press Enter to continue...";
    cin.clear();
    cin.sync();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}