#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <iomanip>

class ItemTracker {
private:
    std::map<std::string, int> itemFrequency;
    std::string inputFile = "CS210_Project_Three_Input_File.txt";
    std::string backupFile = "frequency.dat";

    void loadItems();
    void writeBackup();

public:
    ItemTracker();
    int getItemFrequency(const std::string& item);
    void printAllFrequencies();
    void printHistogram();
};

// Constructor: load items and write backup
ItemTracker::ItemTracker() {
    loadItems();
    writeBackup();
}

// Load items from input file into map
void ItemTracker::loadItems() {
    std::ifstream file(inputFile);
    std::string item;
    while (file >> item) {
        ++itemFrequency[item];
    }
    file.close();
}

// Write frequency map to backup file
void ItemTracker::writeBackup() {
    std::ofstream outFile(backupFile);
    for (const auto& pair : itemFrequency) {
        outFile << pair.first << " " << pair.second << "\n";
    }
    outFile.close();
}

// Return frequency of a specific item
int ItemTracker::getItemFrequency(const std::string& item) {
    return itemFrequency[item];
}

// Print all item frequencies
void ItemTracker::printAllFrequencies() {
    std::cout << "\nItem Frequencies:\n";
    for (const auto& pair : itemFrequency) {
        std::cout << std::setw(12) << std::left << pair.first << " " << pair.second << "\n";
    }
}

// Print histogram using asterisks
void ItemTracker::printHistogram() {
    std::cout << "\nPurchase Histogram:\n";
    for (const auto& pair : itemFrequency) {
        std::cout << std::setw(12) << std::left << pair.first << " ";
        for (int i = 0; i < pair.second; ++i) {
            std::cout << "*";
        }
        std::cout << "\n";
    }
}

// Main menu loop
int main() {
    ItemTracker tracker;
    int choice;
    std::string item;

    do {
        std::cout << "\nCorner Grocer Menu:\n";
        std::cout << "1. Search item frequency\n";
        std::cout << "2. Print all item frequencies\n";
        std::cout << "3. Print histogram\n";
        std::cout << "4. Exit\n";
        std::cout << "Enter your choice (1-4): ";
        std::cin >> choice;

        while (std::cin.fail() || choice < 1 || choice > 4) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Invalid input. Please enter a number between 1 and 4: ";
            std::cin >> choice;
        }

        switch (choice) {
        case 1:
            std::cout << "Enter item name: ";
            std::cin >> item;
            std::cout << item << " was purchased " << tracker.getItemFrequency(item) << " times.\n";
            break;
        case 2:
            tracker.printAllFrequencies();
            break;
        case 3:
            tracker.printHistogram();
            break;
        case 4:
            std::cout << "Exiting program. Goodbye!\n";
            break;
        }
    } while (choice != 4);

    return 0;
}
