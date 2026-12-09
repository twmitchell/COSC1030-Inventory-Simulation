#include <iostream>
#include <vector> 
#include <string>
#include <cctype>

using namespace std;

// Helper function to convert a string to lowercase for case-insensitive comparison
string toLowerCase(string str) {
    for (int i = 0; i < str.length(); ++i) {
        str[i] = tolower(str[i]);
    }
    return str;
}

// Function to return the number of occurrences of the search word in the vector
int GetWordFrequency(vector<string> wordsList, string currWord) {
    int frequency = 0;
    string target = toLowerCase(currWord);
    
    for (int i = 0; i < wordsList.size(); ++i) {
        if (toLowerCase(wordsList[i]) == target) {
            frequency++;
        }
    }
    
    return frequency;
}

int main() {
    int numWords;
    cin >> numWords;
    
    vector<string> wordsList(numWords);
    
    // Read the words into the vector
    for (int i = 0; i < numWords; ++i) {
        cin >> wordsList[i];
    }
    
    // Output each word along with its frequency
    for (int i = 0; i < wordsList.size(); ++i) {
        int freq = GetWordFrequency(wordsList, wordsList[i]);
        cout << wordsList[i] << " " << freq << endl;
    }
    
    return 0;
} 
