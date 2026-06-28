#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <limits>
using namespace std;

// CornerGrocer class handles loading data, counting items,
// printing results, and saving backup data.
class CornerGrocer {
private:
    map<string, int> itemFrequency;  // Stores item names and their counts

public:

    // Loads items from the input file and counts their frequency
    void LoadData(const string& filename) {
        ifstream inputFile(filename);

        // Validate file opening
        if (!inputFile.is_open()) {
            cout << "Error: Could not open input file." << endl;
            return;
        }

        string item;

        // Read each item from the file and increment its count
        while (inputFile >> item) {
            itemFrequency[item]++;
        }

        inputFile.close();
    }

    // Returns the frequency of a specific item
    int GetFrequency(const string& item) {
        if (itemFrequency.find(item) != itemFrequency.end()) {
            return itemFrequency[item];
        }
        return 0;  // Item not found
    }

    // Prints all items and their frequencies
    void PrintAllItems() {
        for (auto& pair : itemFrequency) {
            cout << pair.first << " " << pair.second << endl;
        }
    }

    // Prints a histogram using asterisks for each item's frequency
    void PrintHistogram() {
        for (auto& pair : itemFrequency) {
            cout << pair.first << " ";
            for (int i = 0; i < pair.second; ++i) {
                cout << "*";
            }
            cout << endl;
        }
    }

    // Saves all item frequencies to frequency.dat
    void BackupData() {
        ofstream backup("frequency.dat");

        for (auto& pair : itemFrequency) {
            backup << pair.first << " " << pair.second << endl;
        }

        backup.close();
    }
};

int main() {
    CornerGrocer grocer;

    // Load data from the input file
    grocer.LoadData("CS210_Project_Three_Input_File.txt");

    // SNHU requirement: Create frequency.dat automatically at startup
    grocer.BackupData();

    int choice;
    string item;

    do {
        // Display menu
        cout << "\nCorner Grocer Menu\n";
        cout << "1. Find frequency of an item\n";
        cout << "2. Print all items with frequencies\n";
        cout << "3. Print histogram\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        // Validate numeric input
        if (cin.fail()) {
            cin.clear();  // Reset error state
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Clear buffer
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        switch (choice) {
        case 1:
            // Ask user for item name
            cout << "Enter item name: ";
            cin >> item;

            // Display frequency
            cout << item << " appears " << grocer.GetFrequency(item) << " times.\n";
            break;

        case 2:
            // Print all items and counts
            grocer.PrintAllItems();
            break;

        case 3:
            // Print histogram
            grocer.PrintHistogram();
            break;

        case 4:
            // Exit message (backup already created at startup)
            cout << "Exiting program.\n";
            break;

        default:
            cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 4);

    return 0;
}

