#include <iostream>

using namespace std;

int main() {
    int num1, num2, num3;

    // Read three integer inputs
    cin >> num1 >> num2 >> num3;

    // Assume num1 is the smallest initially
    int smallest = num1;

    // Compare with num2
    if (num2 < smallest) {
        smallest = num2;
    }

    // Compare with num3
    if (num3 < smallest) {
        smallest = num3;
    }
 
    // Output the smallest value followed by a newline
    cout << smallest << endl;

    return 0;
}
