// CSC 10300 | Part 2 | Luis Pineda
#ifndef TEXTGENERATOR_H
#define TEXTGENERATOR_H

#include "BigramModel.h"
#include <string>

void displayMenu();
int getMenuChoice();
std::string getStartingWord(const BigramModel& model);
std::string generateText(const BigramModel& model, std::string word);
void displayText(const std::string& text);
bool saveToFile(const std::string& text);

#endif

/*
AI Citation:
Source: ChatGPT (OpenAI)
Prompt: Declare the functions for the menu, user input, text generation, display, and file saving.
Date: December 14, 2026.
*/
