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

    return 0;
}
