// CSC 10300 | Part 2 | Luis Pineda
#include "TextGenerator.h"
#include <fstream>
#include <iostream>
#include <sstream>
using namespace std;

void displayMenu() {
    cout << "\nBigram Text Generator\n"
         << "1. Generate 50 words\n"
         << "2. Save latest text\n"
         << "3. Exit\n";
}

int getMenuChoice() {
    string line;
    cout << "Choice: ";
    while (getline(cin, line)) {
        istringstream input(line);
        int choice;
        string extra;
        if (input >> choice && !(input >> extra) && choice >= 1 && choice <= 3) {
            return choice;
        }
        cout << "Enter 1, 2, or 3: ";
    }
    return 3;
}

string getStartingWord(const BigramModel& model) {
    string line;
    cout << "Enter one starting word: ";
    while (getline(cin, line)) {
        istringstream input(line);
        string word;
        string extra;
        if (!(input >> word) || input >> extra) {
            cout << "Enter just one word: ";
            continue;
        }

        word = model.cleanWord(word);
        if (!word.empty() && !model.getNextWords(word).empty()) {
            return word;
        }
        cout << "No next word available. Try another word: ";
    }
    return "";
}


string generateText(const BigramModel& model, string word) {
    // Keep the user's starting word.
    string start = word;
    string text = word;

    // Generate 50 additional words after the starting word.
    for (int count = 0; count < 50; ++count) {
        string next = model.pickNextWord(word);

        // Restart if the current word has no successor.
        if (next.empty()) {
            next = start;
        }

        text += " " + next;
        word = next;
    }

    return text;
}


void displayText(const string& text) {
    cout << "\nGenerated text:\n" << text << endl;
}

bool saveToFile(const string& text) {
    ofstream output("output.txt", ios::app);
    output << text << "\n";
    output.close();
    return !output.fail();
}

/*
AI Citation:
Source: ChatGPT (OpenAI)
Prompt: Validate user input, generate 50 words using the bigram model, and save the text to a file.
Date: December 14, 2026.
*/
