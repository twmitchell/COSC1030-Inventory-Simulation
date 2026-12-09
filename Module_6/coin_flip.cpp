#include <iostream>
#include <vector>
#include <cstdlib>
#include <string>
using namespace std;

int main() {
    // srand(123); // Optional: Seed the random number generator

    // Vector to store the results of 500 coin flips
    vector<string> coinFlips;
    string coinFlipResult = "";
    
    // For loop that iterates 500 times, generates a flip, and pushes it to the vector
    for (int i = 0; i < 500; ++i) {
        int thisRandomNumber = rand();
        if ((thisRandomNumber % 2) == 0) {
            coinFlipResult = "Heads";
        } else {
            coinFlipResult = "Tails";
        }
        coinFlips.push_back(coinFlipResult);
    }

    // Count the number of heads
    int headsCount = 0;

    for (const auto& flip : coinFlips) {  
        if (flip == "Heads") {
            ++headsCount;
        }
    }

    // Output results
    cout << "Number of Heads: " << headsCount << '\n';
    cout << "Number of Tails: " << coinFlips.size() - headsCount << '\n';

    return 0;
}
