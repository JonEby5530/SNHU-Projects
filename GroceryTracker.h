// Name: Jon Eby
// Course: CS 210 - Programming Languages
// School: Southern New Hampshire University
// Project Three - Corner Grocer
// File: GroceryTracker.h

#ifndef GROCERY_TRACKER_H
#define GROCERY_TRACKER_H
#include <map>
#include <string>
class GroceryTracker {
public:
    bool LoadData(const std::string& fileName);
    bool SaveFrequencyData(const std::string& fileName) const;
    int GetItemFrequency(const std::string& itemName) const;
    void DisplayFrequencies() const;
    void DisplayHistogram() const;
private:
    std::map<std::string, int> itemFrequencies;
};
#endif
