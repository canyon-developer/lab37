#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int sum_ascii(string text) {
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

    // Next step: read every code and add its ASCII sum to the total.
    string code;
    long long grandTotal = 0;

    while (inputFile >> code) {
        grandTotal += sum_ascii(code);
    }

    inputFile.close();
    cout << "Grand total: " << grandTotal << endl;

    return 0;
}
