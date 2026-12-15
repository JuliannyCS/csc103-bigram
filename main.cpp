// CSC 10300 Final Project | Julianny Castillo & Luis Pineda
// Part 2 | Luis Pineda
#include <cstdlib>
#include <ctime>
#include <iostream>
#include "TextGenerator.h"
using namespace std;

int main() {
    srand(time(0));

    BigramModel model;
    if (!model.train("training.txt")) {
        cout << "Could not load training.txt. Check the file and its contents.\n";
        return 1;
    }

    cout << "Loaded " << model.getTotalWords() << " words.\n";
    string text;

    while (true) {
        displayMenu();
        int choice = getMenuChoice();

        if (choice == 1) {
            string word = getStartingWord(model);
            if (word.empty()) {
                break;
            }
            text = generateText(model, word);
            displayText(text);
        }
        else if (choice == 2) {
            if (text.empty()) {
                cout << "Generate text first.\n";
            }
            else if (saveToFile(text)) {
                cout << "Saved to output.txt.\n";
            }
            else {
                cout << "Could not save output.txt.\n";
            }
        }
        else if (choice == 3) {
            break;
        }
    }
    return 0;
}

/*
AI Citation:
Source: ChatGPT (OpenAI)
Prompt: Set up the menu loop, seed the random number generator, and load the training file.
Date: December 14, 2026.
*/
