#pragma once
#include <string>

void printSeparator(char c = '-', int width = 70);
void printHeader(const std::string& title);
int  readInt(const std::string& prompt);
std::string readString(const std::string& prompt);
void pressEnterToContinue();
