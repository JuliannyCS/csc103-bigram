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
