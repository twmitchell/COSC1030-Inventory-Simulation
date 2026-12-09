#include <iostream>
#include <iomanip>
#include "Triangle.h"

using namespace std;

int main() {
    // Declare two Triangle objects
    Triangle triangle1;
    Triangle triangle2;
    
    double base1, height1;
    double base2, height2;

    // Read four floating-point values from standard input
    cin >> base1 >> height1;
    cin >> base2 >> height2;

    // Set dimensions using member functions
    triangle1.SetBase(base1);
    triangle1.SetHeight(height1);

    triangle2.SetBase(base2);
    triangle2.SetHeight(height2);

    // Format all floating-point outputs to two decimal places
    cout << fixed << setprecision(2);

    // Compare areas and output the smaller one
    if (triangle1.GetArea() < triangle2.GetArea()) {
        cout << "Triangle with smaller area:" << endl;
        triangle1.PrintInfo();
    } else {
        cout << "Triangle with smaller area:" << endl;
        triangle2.PrintInfo();
    }

    return 0;
}
