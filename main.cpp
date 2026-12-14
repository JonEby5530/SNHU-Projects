// Name: Jon Eby
// Course: CS 210 - Programming Languages
// School: Southern New Hampshire University
// Project Three - Corner Grocer
// File: main.cpp

#include "GroceryTracker.h"
#include <iostream>
#include <sstream>
#include <string>

void DisplayMenu() {
    std::cout << "\n===== CORNER GROCER TRACKER =====\n"
              << "1. Search for an item\n"
              << "2. Display all item frequencies\n"
              << "3. Display purchase histogram\n"
              << "4. Exit program\n"
              << "Enter your selection (1-4): ";
}

int main() {
    GroceryTracker tracker;
    // Load records and create the backup before accepting user input.
    if (!tracker.LoadData("CS210_Project_Three_Input_File.txt")) {
        std::cerr << "Error: Unable to read grocery data.\n";
        return 1;
    }
    if (!tracker.SaveFrequencyData("frequency.dat")) {
        std::cerr << "Error: Unable to create backup file.\n";
        return 1;
    }
    std::cout << "Purchase records loaded. Backup created.\n";
    std::string line;
    while (true) {
        DisplayMenu();
        if (!std::getline(std::cin, line)) break;
        std::istringstream input(line);
        int choice = 0;
        char extra;
        // Reject invalid numbers, trailing characters and empty input.
        if (!(input >> choice) || (input >> extra) || choice < 1 || choice > 4) {
            std::cout << "Invalid selection. Enter a number from 1 to 4.\n";
            continue;
        }
        switch (choice) {
        case 1: {
            std::cout << "Enter grocery item: ";
            if (!std::getline(std::cin, line)) return 0;
            const auto first = line.find_first_not_of(" \t\r\n");
            if (first == std::string::npos) {
                std::cout << "Please enter a valid item name.\n";
                break;
            }
            line = line.substr(first, line.find_last_not_of(" \t\r\n") - first + 1);
            std::cout << line << " was purchased " << tracker.GetItemFrequency(line)
                      << " time(s).\n";
            break;
        }
        case 2: tracker.DisplayFrequencies(); break;
        case 3: tracker.DisplayHistogram(); break;
        case 4: std::cout << "Thank you for using Corner Grocer!\n"; return 0;
        }
    }
    return 0;
}
