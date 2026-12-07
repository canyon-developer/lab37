#include <iostream>
#include <string>
using namespace std;

int sum_ascii(const string &text) {
    int total = 0;
    for (unsigned char character : text)
        total += int(character);
    return total;
}

int main() {
    const string sample = "ABC";
    cout << "ASCII sum of \"" << sample << "\": " << sum_ascii(sample) << '\n';
    cout << "Manual check: 65 + 66 + 67 = 198\n";

    string text;
    cout << "\nEnter a string: ";
    if (!getline(cin, text)) {
        cout << "Could not read a string.\n";
        return 1;
    }

    cout << "ASCII sum of \"" << text << "\": " << sum_ascii(text) << '\n';
    return 0;
}
