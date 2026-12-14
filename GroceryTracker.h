#ifndef GROCERYTRACKER_H
#define GROCERYTRACKER_H

#include <iostream>
#include <string>
#include <map>

class GroceryTracker {
private:
    // Stores grocery items and their purchase frequencies.
    std::map<std::string, int> itemFrequencies;

public:
    // Reads grocery purchase records from the input file.
    bool LoadData(const std::string& fileName);

    // Creates a backup file containing item frequencies.
    bool SaveBackup(const std::string& fileName) const;

    // Returns the purchase frequency of a specific item.
    int GetFrequency(const std::string& item) const;

    // Displays all grocery items and their frequencies.
    void DisplayFrequencies() const;

    // Displays a text-based purchase histogram.
    void DisplayHistogram() const;
};

#endif
