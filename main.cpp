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

    // First step: read one code and check its ASCII sum.
    string code;
    if (inputFile >> code) {
        cout << "First code: " << code << endl;
        cout << "ASCII sum: " << sum_ascii(code) << endl;
    }
    else {
        cout << "Could not read a code from the file." << endl;
        return 1;
    }

    inputFile.close();
    return 0;
}
