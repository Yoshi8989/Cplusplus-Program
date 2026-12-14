
#include "GroceryTracker.h"
#include <iostream>
#include <string>
#include <cctype>

using namespace std;

// Displays the main menu.
void DisplayMenu() {
    cout << "\n========================================\n";
    cout << "           THE CORNER GROCER\n";
    cout << "         Grocery Tracking System\n";
    cout << "========================================\n";
    cout << "1. Search for an item\n";
    cout << "2. Display all item frequencies\n";
    cout << "3. Display purchase histogram\n";
    cout << "4. Exit program\n";
    cout << "========================================\n";
    cout << "Enter your selection: ";
}

// Formats an item name to match the input file.
string FormatItemName(string item) {
    for (char& character : item) {
        character = static_cast<char>(
            tolower(static_cast<unsigned char>(character)));
    }

    if (!item.empty()) {
        item[0] = static_cast<char>(
            toupper(static_cast<unsigned char>(item[0])));
    }

    return item;
}

int main() {
    GroceryTracker tracker;
    string choice;
    string item;

    // Load grocery records before displaying the menu.
    if (!tracker.LoadData("CS210_Project_Three_Input_File.txt")) {
        return 1;
    }

    // Automatically create the required backup file.
    if (!tracker.SaveBackup("frequency.dat")) {
        return 1;
    }

    cout << "Welcome to the Corner Grocer!\n";
    cout << "Grocery records loaded successfully.\n";
    cout << "Backup file created successfully.\n";

    // Continue displaying the menu until the user exits.
    do {
        DisplayMenu();

        // Handle closed or unavailable input.
        if (!getline(cin, choice)) {
            break;
        }

        if (choice == "1") {
            cout << "\nEnter the grocery item: ";

            if (!getline(cin, item)) {
                break;
            }

            // Validate that the item name is not empty.
            if (item.find_first_not_of(" \t") == string::npos) {
                cout << "Invalid input. Enter an item name.\n";
                continue;
            }

            // Remove extra spaces and normalize capitalization.
            item.erase(0, item.find_first_not_of(" \t"));
            item.erase(item.find_last_not_of(" \t") + 1);
            item = FormatItemName(item);

            int frequency = tracker.GetFrequency(item);

            cout << "\nItem: " << item << endl;
            cout << "Purchase frequency: " << frequency << endl;

            if (frequency == 0) {
                cout << "This item was not found in the records.\n";
            }
        }
        else if (choice == "2") {
            tracker.DisplayFrequencies();
        }
        else if (choice == "3") {
            tracker.DisplayHistogram();
        }
        else if (choice == "4") {
            cout << "\nThank you for using the Corner Grocer!\n";
            cout << "Have a great day!\n";
        }
        else {
            // Reject invalid menu selections.
            cout << "\nInvalid selection. Please enter 1-4.\n";
        }

    } while (choice != "4");

    return 0;
}
