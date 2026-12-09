#include <iostream>
#include <iomanip>

using namespace std;

int main() {
    int num1, num2, num3, num4;

    // Read four integer inputs
    cin >> num1 >> num2 >> num3 >> num4;

    // Part 1: Integer arithmetic
    int intProduct = num1 * num2 * num3 * num4;
    int intAverage = (num1 + num2 + num3 + num4) / 4;

    // Part 2: Floating-point arithmetic conversion
    double doubleProduct = static_cast<double>(num1) * num2 * num3 * num4;
    double doubleAverage = (static_cast<double>(num1) + num2 + num3 + num4) / 4.0;

    // Format output to fixed precision with 3 decimal places for doubles
    cout << fixed << setprecision(3);

    // Print integer outputs (Part 1)
    cout << intProduct << " " << intAverage << endl;

    // Print floating-point outputs (Part 2)
    cout << doubleProduct << " " << doubleAverage << endl;

    return 0;
}
