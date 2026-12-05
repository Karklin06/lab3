#include <windows.h>
#include <set>
#include <iostream>
#include <string>
#include "game.h"

bool isValidGuess(const std::string& s) {
    if (s.size() != 4) return false;
    for (char c : s) if (c < '0' || c > '9') return false;
    return std::set<char>(s.begin(), s.end()).size() == 4;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    std::string secret = generateSecret();
    int attempts = 0;

    std::cout << "Игра \"Быки и коровы\". Угадайте число из 4 разных цифр.\n";

    while (true) {
        std::string guess;
        do {
            std::cout << "Введите ваш вариант: ";
            std::cin >> guess;
            if (!isValidGuess(guess))
                std::cout << "Ошибка: введите 4 разные цифры (например, 1356).\n";
        } while (!isValidGuess(guess));

        ++attempts;
        int bulls = 0, cows = 0;
        countBullsAndCows(secret, guess, bulls, cows);

        std::cout << bulls << " бык" << (bulls % 10 == 1 && bulls != 11 ? "" : "а")
                  << " и " << cows << " коров" << (cows % 10 == 1 && cows != 11 ? "а" : "а") << ".\n";

        if (bulls == 4) {
            std::cout << "Поздравляю! Вы угадали за " << attempts << " попыток.\n";
            break;
        }
    }
    return 0;
}
