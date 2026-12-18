// BigramModel.cpp
// Part 1: training the model, counting bigrams, and picking next words.

#include "BigramModel.h"
#include <fstream>   // reading the training file
#include <cctype>    // isalpha, tolower
#include <cstdlib>   // rand
using namespace std;

// Turns a raw word into a clean one: lowercase letters only.
// Apostrophes are kept so words like "don't" stay the same.
// Example: "The," -> "the"
string BigramModel::cleanWord(const string& word) const {
    string result = "";

    for (char c : word) {
        // unsigned char prevents errors with special characters
        if (isalpha((unsigned char)c) || c == '\'') {
            result += tolower((unsigned char)c);
        }
    }

    return result;
}


// Adds 1 to the number of times "second" came right after "first".
void BigramModel::addBigram(const string& first, const string& second) {
    bigrams[first][second]++;
}

// Reads the training file word by word and counts every bigram.
// Returns false if the file can't be opened or has no words.
bool BigramModel::train(const string& filename) {
    ifstream file(filename);
    if (!file) {
        return false;
    }

    // Start fresh in case train is called more than once
    bigrams.clear();
    totalWords = 0;

    string raw;
    string previous = "";

    while (file >> raw) {
        string word = cleanWord(raw);

        // Skip things with no letters, like "--"
        if (word.empty()) {
            continue;
        }

        totalWords++;

        // Every word except the first one forms a pair with the word before it
        if (previous != "") {
            addBigram(previous, word);
        }
        previous = word;
    }

    file.close();
    return totalWords > 0;
}

