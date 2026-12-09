#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    // Seed the random number generator with current time
    srand(static_cast<unsigned int>(time(0)));

    // Generate a random number between 1 and 100
    int randomNumber = rand() % 100 + 1;
    int userGuess = 0;
    int guessCount = 0;

    cout << "Welcome to the Random Number Guessing Game!" << endl;
    cout << "I have chosen a number between 1 and 100." << endl;

    // do-while loop to prompt user until they guess correctly
    do {
        cout << "Enter your guess: ";
        cin >> userGuess;

        // while loop to increment and track guess count
        while (userGuess != randomNumber) {
            guessCount++; // Count the current attempt

            if (userGuess > randomNumber) {
                cout << "Too high, try again." << endl;
            } else {
                cout << "Too low, try again." << endl;
            }
            break; // Exit while loop to get the next guess in the do-while loop
        }

    } while (userGuess != randomNumber);

    // Account for the final correct guess in the count
    guessCount++;

    cout << "\nCongratulations! You guessed the correct number: " << randomNumber << endl;
    cout << "Total number of guesses made: " << guessCount << endl;

    return 0;
}
