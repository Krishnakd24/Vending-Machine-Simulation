#include<iostream>
#include<string>
#include<limits>
#include "owner.h"
using namespace std;

int main() {
    int choice;
    while (true) {
        cout << "\n=========================\n";
        cout << "    VENDING MACHINE      \n";
        cout << "=========================\n";
        cout << "1. Buyer\n";
        cout << "2. Admin\n";
        cout << "3. Exit\n";
        cout << "\nEnter Choice: ";
        
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a valid choice (1-3).\n";
            continue;
        }
        
        try {
            if (choice == 1) {
                buyer();
            }
            else if (choice == 2) {
                owner();
            }
            else if (choice == 3) {
                cout << "Goodbye!\n";
                break;
            }
            else {
                cout << "Invalid choice. Please select 1, 2, or 3.\n";
            }
        } catch (const exception& e) {
            cout << "\n[System Error] " << e.what() << "\n\n";
        }
    }
    return 0;
}