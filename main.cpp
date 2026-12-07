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

int main() {
    ifstream inputFile("lab-37-data.txt");

    if (!inputFile) {
        cout << "Could not open the file." << endl;
        return 1;
    }

    // Stage 2: put every code in the list for its hash index.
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

    // Stage 3: display the first 100 map entries and their lists.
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

    return 0;
}
