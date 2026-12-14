// Name: Jon Eby
// Course: CS 210 - Programming Languages
// School: Southern New Hampshire University
// Project Three - Corner Grocer
// File: GroceryTracker.cpp

#include "GroceryTracker.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cctype>

// Normalize search terms without changing the original item labels.
static std::string Lowercase(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(),
        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return value;
}

bool GroceryTracker::LoadData(const std::string& fileName) {
    std::ifstream input(fileName);
    if (!input) return false;
    itemFrequencies.clear();
    std::string item;
    // Each word represents one purchase.
    while (input >> item) ++itemFrequencies[item];
    return input.eof() && !input.bad();
}

bool GroceryTracker::SaveFrequencyData(const std::string& fileName) const {
    std::ofstream output(fileName);
    if (!output) return false;
    for (const auto& item : itemFrequencies)
        output << item.first << ' ' << item.second << '\n';
    output.close();
    return !output.fail();
}

int GroceryTracker::GetItemFrequency(const std::string& itemName) const {
    int total = 0;
    const std::string search = Lowercase(itemName);
    for (const auto& item : itemFrequencies)
        if (Lowercase(item.first) == search) total += item.second;
    return total;
}

void GroceryTracker::DisplayFrequencies() const {
    std::cout << "\nITEM PURCHASE FREQUENCIES\n";
    for (const auto& item : itemFrequencies)
        std::cout << std::left << std::setw(16) << item.first << item.second << '\n';
}

void GroceryTracker::DisplayHistogram() const {
    std::cout << "\nITEM PURCHASE HISTOGRAM\n";
    // One asterisk represents one purchase.
    for (const auto& item : itemFrequencies)
        std::cout << std::left << std::setw(16) << item.first
                  << std::string(item.second, '*') << '\n';
}
