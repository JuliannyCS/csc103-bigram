// BigramModel.h
// CSC 10300 Final Project - Julianny Castillo & Luis Pineda
//
// Part 1 (Juli): this class - training, bigram counting, search.
// Part 2 (Luis): menu, user prompt, generating 50 words, saving to file.
//
// Luis, you only need to call the PUBLIC functions below from main.cpp.
// Remember to call srand(time(0)) once at the start of main().

#ifndef BIGRAMMODEL_H
#define BIGRAMMODEL_H

#include <string>
#include <vector>
#include <map>

class BigramModel {
public:
    // Reads the training text and counts every pair of words.
    // Returns true if the file opened and had words, false otherwise.
    bool train(const std::string& filename);

    // Returns every word that has appeared right after `word`
    // (each one listed once). Returns an empty vector if none.
    std::vector<std::string> getNextWords(const std::string& word) const;

    // Picks a random next word using rand(), weighted by how often
    // each pair appeared. Returns "" if `word` has no next words.
    std::string pickNextWord(const std::string& word) const;

    // True if `word` appears in the training text.
    bool hasWord(const std::string& word) const;

    // How many times `second` came right after `first`.
    int getBigramCount(const std::string& first, const std::string& second) const;

    int getTotalWords() const;

    // Luis, you can use this on the user's prompt so it matches the model.
    std::string cleanWord(const std::string& word) const;

private:
    // bigrams["the"]["cat"] = number of times "the cat" appeared
    std::map<std::string, std::map<std::string, int>> bigrams;
    int totalWords = 0;

    void addBigram(const std::string& first, const std::string& second);
};

#endif
