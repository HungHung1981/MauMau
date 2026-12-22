#include <iostream>
#include <string>
#include <vector>

#include "Game.h"
#include "SkipBoGame.h"
#include "UnoGame.h"

namespace {

bool readPlayerCount(std::size_t& count) {
    while (true) {
        std::cout << "How many players? [2-6, Q to quit]: ";
        std::string input;
        if (!(std::cin >> input)) return false;
        if (input == "q" || input == "Q") return false;
        try {
            std::size_t parsedLength = 0;
            const unsigned long parsed = std::stoul(input, &parsedLength);
            if (parsedLength == input.size() && parsed >= 2 && parsed <= 6) {
                count = static_cast<std::size_t>(parsed);
                return true;
            }
        } catch (const std::exception&) {
        }
        std::cout << "Please enter a number from 2 to 6.\n";
    }
}

bool readGameChoice(int& gameChoice) {
    while (true) {
        std::cout << "\nChoose a game:\n"
            << "1. MauMau\n"
            << "2. UNO\n"
            << "3. Skip-Bo\n"
            << "Enter 1, 2, or 3 (Q to quit): ";
        std::string input;
        if (!(std::cin >> input)) return false;
        if (input == "q" || input == "Q") return false;
        if (input == "1" || input == "2" || input == "3") {
            gameChoice = input[0] - '0';
            return true;
        }
        std::cout << "Please choose 1, 2, or 3.\n";
    }
}

bool readPlayerSetup(std::size_t count, PlayerSetup& setup) {
    setup.clear();
    setup.reserve(count);
    for (std::size_t i = 0; i < count; ++i) {
        while (true) {
            std::cout << "Player " << i + 1 << ": Human or AI? [H/A, Q to quit]: ";
            std::string input;
            if (!(std::cin >> input)) return false;
            if (input == "q" || input == "Q") return false;
            if (input == "h" || input == "H") {
                setup.push_back(true);
                break;
            }
            if (input == "a" || input == "A") {
                setup.push_back(false);
                break;
            }
            std::cout << "Please enter H for human or A for AI.\n";
        }
    }
    return true;
}

bool configureLegacyGame(int argc, char** argv, std::size_t& playerCount, PlayerSetup& setup) {
    if (argc < 2 || argc > 3) return false;
    try {
        std::size_t parsedLength = 0;
        const unsigned long parsed = std::stoul(argv[1], &parsedLength);
        if (parsedLength != std::string(argv[1]).size() || parsed < 2 || parsed > 6) {
            return false;
        }
        playerCount = static_cast<std::size_t>(parsed);
    } catch (const std::exception&) {
        return false;
    }

    bool useAI = false;
    if (argc == 3) {
        const std::string aiChoice(argv[2]);
        if (aiChoice == "AI" || aiChoice == "ai") {
            useAI = true;
        } else if (aiChoice != "no" && aiChoice != "NO") {
            return false;
        }
    }
    setup.assign(playerCount, !useAI);
    if (useAI) setup[0] = true;
    return true;
}

}

int main(int argc, char** argv) {
    std::cout << "MauMau with code by Tech-Mouse. For Sofia" << std::endl;
    if (argc == 2 && std::string(argv[1]) == "--help") {
        std::cout << "Usage: Mau-Mau.exe [number of players] [AI|no]\n"
            << "Run without arguments to choose MauMau, UNO, or Skip-Bo and set each player as Human or AI.\n"
            << "Example: Mau-Mau.exe 4 AI\n";
        return 0;
    }

    std::size_t playerCount = 0;
    PlayerSetup setup;
    int gameChoice = 1;
    if (!configureLegacyGame(argc, argv, playerCount, setup)) {
        if (argc > 1) {
            std::cout << "Invalid arguments. Run Mau-Mau.exe --help for usage.\n";
            return 1;
        }
        if (!readGameChoice(gameChoice) || !readPlayerCount(playerCount) ||
            !readPlayerSetup(playerCount, setup)) {
            std::cout << "Quitting...\n";
            return 0;
        }
    }

    if (gameChoice == 1) {
        Game game;
        game.prepare(setup);
        game.play();
    } else if (gameChoice == 2) {
        UnoGame game;
        game.prepare(setup);
        game.play();
    } else {
        SkipBoGame game;
        game.prepare(setup);
        game.play();
    }
    return 0;
}
