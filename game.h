#ifndef GAME_H
#define GAME_H

#include <string>

std::string generateSecret();

void countBullsAndCows(const std::string& secret, const std::string& guess,
                       int& bulls, int& cows);

#endif
