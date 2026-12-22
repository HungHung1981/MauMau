#pragma once

#include "PlayerSetup.h"

#include <array>
#include <vector>

class SkipBoGame {
    struct Player {
        bool human;
        std::vector<int> stock;
        std::vector<int> hand;
        std::array<std::vector<int>, 4> discard;
    };

    std::vector<Player> players;
    std::vector<int> drawPile;
    std::array<std::vector<int>, 4> building;
    std::size_t currentPlayer = 0;

    void createDeck();
    int drawCard();
    void refillHand(Player& player);
    bool playFrom(Player& player, char source, int index, int buildingIndex);
    bool findAiPlay(int& source, int& sourceIndex, int& buildingIndex) const;
    void printTurn() const;

public:
    void prepare(const PlayerSetup& playerSetup);
    void play();
};
