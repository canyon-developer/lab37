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
    // Stage 1: test the function with a hand-checked example.
    const string sample = "ABC";
    cout << "ASCII sum of \"" << sample << "\": " << sum_ascii(sample) << '\n';
    cout << "Manual check: 65 + 66 + 67 = 198\n";
    return 0;
}
