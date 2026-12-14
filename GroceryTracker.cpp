
#include "GroceryTracker.h"
#include <fstream>
#include <iomanip>

// Reads the input file and counts each grocery item.
bool GroceryTracker::LoadData(const std::string& fileName) {
    std::ifstream inputFile(fileName);
    std::string item;

    // Verify that the input file opened successfully.
    if (!inputFile.is_open()) {
        std::cerr << "Error: Unable to open input file."
            << std::endl;
        return false;
    }

    itemFrequencies.clear();

    // Increase the frequency each time an item appears.
    while (inputFile >> item) {
        itemFrequencies[item]++;
    }

    inputFile.close();
    return true;
}

// Creates a backup file containing all item frequencies.
bool GroceryTracker::SaveBackup(const std::string& fileName) const {
    std::ofstream outputFile(fileName);

    if (!outputFile.is_open()) {
        std::cerr << "Error: Unable to create backup file."
            << std::endl;
        return false;
    }

    // Write each grocery item and its frequency.
    for (const auto& entry : itemFrequencies) {
        outputFile << entry.first << " "
            << entry.second << std::endl;
    }

    outputFile.close();
    return !outputFile.fail();
}

// Menu Option 1: Returns the frequency of a specific item.
int GroceryTracker::GetFrequency(const std::string& item) const {
    auto result = itemFrequencies.find(item);

    if (result != itemFrequencies.end()) {
        return result->second;
    }

    // Return zero if the item does not exist.
    return 0;
}

// Menu Option 2: Displays all grocery frequencies.
void GroceryTracker::DisplayFrequencies() const {
    std::cout << "\n========================================\n";
    std::cout << "        GROCERY ITEM FREQUENCIES\n";
    std::cout << "========================================\n";

    std::cout << std::left << std::setw(20) << "Item"
        << "Quantity" << std::endl;

    std::cout << "----------------------------------------\n";

    for (const auto& entry : itemFrequencies) {
        std::cout << std::left << std::setw(20)
            << entry.first << entry.second << std::endl;
    }

    std::cout << "========================================\n";
}

// Menu Option 3: Displays a text-based histogram.
void GroceryTracker::DisplayHistogram() const {
    std::cout << "\n========================================\n";
    std::cout << "       GROCERY PURCHASE HISTOGRAM\n";
    std::cout << "========================================\n";

    // Each asterisk represents one purchase.
    for (const auto& entry : itemFrequencies) {
        std::cout << std::left << std::setw(15)
            << entry.first
            << std::string(entry.second, '*')
            << std::endl;
    }

    std::cout << "========================================\n";
}
