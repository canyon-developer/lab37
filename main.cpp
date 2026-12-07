// Name : Guimei Lin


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

bool valid_key(string key) {
    if (key.length() != 12) {
        return false;
    }

    for (int i = 0; i < 12; i++) {
        char ch = key[i];
        if (!((ch >= '0' && ch <= '9') || (ch >= 'A' && ch <= 'F'))) {
            return false;
        }
    }
    return true;
}

bool read_key(string prompt, string &key) {
    cout << prompt;
    if (!getline(cin, key)) {
        return false;
    }

    if (!valid_key(key)) {
        cout << "Keys must have 12 characters using 0-9 and A-F." << endl;
        return false;
    }
    return true;
}

bool key_exists(map<int, list<string>> &hash_table, string key) {
    int index = gen_hash_index(key);

    // Check for the bucket before using [] so a search cannot add a bucket.
    if (hash_table.count(index) == 0) {
        return false;
    }

    for (string value : hash_table[index]) {
        if (value == key) {
            return true;
        }
    }
    return false;
}

// Milestone 2: search for the exact code inside its bucket.
void search_key(map<int, list<string>> &hash_table) {
    string key;
    if (!read_key("Enter a key to search: ", key)) {
        return;
    }

    if (key_exists(hash_table, key)) {
        cout << "Found key " << key << " in bucket "
             << gen_hash_index(key) << "." << endl;
    }
    else {
        cout << "Key " << key << " was not found." << endl;
    }
}

// Milestone 3: add a new code without adding duplicates.
void add_key(map<int, list<string>> &hash_table) {
    string key;
    if (!read_key("Enter a key to add: ", key)) {
        return;
    }

    if (key_exists(hash_table, key)) {
        cout << "Key " << key << " already exists." << endl;
        return;
    }

    int index = gen_hash_index(key);
    hash_table[index].push_back(key);
    cout << "Added key " << key << "." << endl;
}

// Milestone 4: remove only the requested code.
void remove_key(map<int, list<string>> &hash_table) {
    string key;
    if (!read_key("Enter a key to remove: ", key)) {
        return;
    }

    if (!key_exists(hash_table, key)) {
        cout << "Key " << key << " was not found." << endl;
        return;
    }

    int index = gen_hash_index(key);
    hash_table[index].remove(key);
    if (hash_table[index].empty()) {
        hash_table.erase(index);
    }

    cout << "Removed key " << key << "." << endl;
}

// Milestone 5: move the replacement code to its correct bucket.
void modify_key(map<int, list<string>> &hash_table) {
    string oldKey;
    if (!read_key("Enter the key to modify: ", oldKey)) {
        return;
    }

    if (!key_exists(hash_table, oldKey)) {
        cout << "Key " << oldKey << " was not found." << endl;
        return;
    }

    string newKey;
    if (!read_key("Enter the replacement key: ", newKey)) {
        return;
    }

    if (oldKey == newKey) {
        cout << "The new key is the same as the old key." << endl;
        return;
    }

    if (key_exists(hash_table, newKey)) {
        cout << "Key " << newKey << " already exists." << endl;
        return;
    }

    int oldIndex = gen_hash_index(oldKey);
    int newIndex = gen_hash_index(newKey);

    hash_table[newIndex].push_back(newKey);
    hash_table[oldIndex].remove(oldKey);
    if (hash_table[oldIndex].empty()) {
        hash_table.erase(oldIndex);
    }

    cout << "Changed key " << oldKey << " to " << newKey << "." << endl;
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

    string choice;
    while (true) {
        cout << "\nLab 38 Menu" << endl;
        cout << "1. Print first 100 entries" << endl;
        cout << "2. Search for a key" << endl;
        cout << "3. Add a key" << endl;
        cout << "4. Remove a key" << endl;
        cout << "5. Modify a key" << endl;
        cout << "6. Exit" << endl;
        cout << "Choice: ";

        if (!getline(cin, choice)) {
            break;
        }

        if (choice == "1") {
            print_entries(hash_table);
        }
        else if (choice == "2") {
            search_key(hash_table);
        }
        else if (choice == "3") {
            add_key(hash_table);
        }
        else if (choice == "4") {
            remove_key(hash_table);
        }
        else if (choice == "5") {
            modify_key(hash_table);
        }
        // Milestone 6: leave the menu and end the program.
        else if (choice == "6") {
            cout << "Goodbye." << endl;
            break;
        }
        else {
            cout << "Invalid choice. Please choose a listed option." << endl;
        }

        if (!cin) {
            break;
        }
    }

    return 0;
}
