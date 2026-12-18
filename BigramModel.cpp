// BigramModel.cpp
// CSC 10300 Final Project - Julianny Castillo & Luis Pineda
// Part 1 (Julianny): training the model, counting bigrams, and picking next words.
//
// Training text (training.txt):
//   Lewis Carroll, "Alice's Adventures in Wonderland," Chapters I-II.
//   Project Gutenberg, https://www.gutenberg.org/ebooks/11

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

// Returns every word that came right after "word" (each listed once).
// Returns an empty vector if "word" was never followed by anything.
vector<string> BigramModel::getNextWords(const string& word) const {
    vector<string> nextWords;

    auto it = bigrams.find(word); // idea from Claude.ai: find instead of [] so the map isn't changed
    if (it == bigrams.end()) {
        return nextWords;
    }

    for (const auto& pair : it->second) {
        nextWords.push_back(pair.first);
    }

    return nextWords;
}

// Picks a random next word. Words that appeared more often
// after "word" have a higher chance of being picked.
// Uses a linear search: goes through the possible next words one by one,
// subtracting each count, until it finds where the random number lands.
// Returns "" if "word" has no next words.
string BigramModel::pickNextWord(const string& word) const {
    auto it = bigrams.find(word);
    if (it == bigrams.end()) {
        return "";
    }

    // Add up how many times any word came after "word"
    int total = 0;
    for (const auto& pair : it->second) {
        total += pair.second;
    }

    // Pick a random number from 0 to total - 1
    int target = rand() % total;

    // Go through the words until we reach that number
    for (const auto& pair : it->second) {
        if (target < pair.second) {
            return pair.first;
        }
        target -= pair.second;
    }

    return "";  // should never reach this line
}

// Returns true if "word" appears anywhere in the training text.
// Uses a linear search through every entry in the map, because the
// last word of the text only shows up as a "next" word.
bool BigramModel::hasWord(const string& word) const {
    if (bigrams.count(word) > 0) {
        return true;
    }

    // The last word of the text only shows up as a "next" word
    for (const auto& entry : bigrams) {
        if (entry.second.count(word) > 0) {   // Claude.ai suggested me also checking the inner maps, since the last word only appears there
            return true;
        }
    }

    return false;
}

// Returns how many times "second" came right after "first".
int BigramModel::getBigramCount(const string& first, const string& second) const {
    auto it = bigrams.find(first);
    if (it == bigrams.end()) {
        return 0;
    }

    auto inner = it->second.find(second);
    if (inner == it->second.end()) {
        return 0;
    }

    return inner->second;
}

// Returns the total number of words read during training.
int BigramModel::getTotalWords() const {
    return totalWords;
}
