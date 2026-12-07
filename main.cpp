#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <list>
using namespace std;

int gen_hash_index(string text) {
    int total = 0;
    for (int i = 0; i < (int)text.length(); i++) {
        total += (int)text[i];
    }
    return total;
}

// Milestone 1: print the first 100 map entries.
void print_entries(map<int, list<string>> &hash_table) {
    if (hash_table.empty()) {
        cout << "The hash table is empty." << endl;
        return;
    }

    cout << "First 100 map entries:" << endl;
    int displayed = 0;

    for (auto &entry : hash_table) {
        if (displayed == 100) {
            break;
        }

        cout << "Hash index " << entry.first << ": ";
        for (string value : entry.second) {
            cout << value << " ";
        }
        cout << endl;
        displayed++;
    }
}

int main() {
    ifstream inputFile("lab-37-data.txt");

    if (!inputFile) {
        cout << "Could not open the file." << endl;
        return 1;
    }

    map<int, list<string>> hash_table;
    string code;
    int codeCount = 0;

    while (inputFile >> code) {
        int index = gen_hash_index(code);
        hash_table[index].push_back(code);
        codeCount++;
    }

    inputFile.close();
    cout << "Codes loaded: " << codeCount << endl;
    cout << "Hash table entries: " << hash_table.size() << endl;

    // Step 1: show the menu once and handle one choice.
    cout << "\nLab 38 Menu" << endl;
    cout << "1. Print first 100 entries" << endl;
    cout << "Choice: ";

    string choice;
    if (!getline(cin, choice)) {
        return 0;
    }

    if (choice == "1") {
        print_entries(hash_table);
    }
    else {
        cout << "Invalid choice. Please choose a listed option." << endl;
    }

    return 0;
}
