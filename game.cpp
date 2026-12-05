#include "game.h"
#include <algorithm>
#include <random>
#include <set>
#include <string>

std::string generateSecret() {
    std::string digits = "0123456789";
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(digits.begin(), digits.end(), g);
    return digits.substr(0, 4);
}

void countBullsAndCows(const std::string& secret, const std::string& guess,
                       int& bulls, int& cows) {
    bulls = 0; cows = 0;
    for (size_t i = 0; i < secret.size(); ++i)
        if (secret[i] == guess[i]) ++bulls;

    std::string s = secret, g = guess;
    for (int i = static_cast<int>(s.size()) - 1; i >= 0; --i)
        if (s[i] == g[i]) {
            s.erase(s.begin() + i);
            g.erase(g.begin() + i);
        }

    for (char c : g) {
        auto it = std::find(s.begin(), s.end(), c);
        if (it != s.end()) {
            ++cows;
            s.erase(it);
        }
    }
}
