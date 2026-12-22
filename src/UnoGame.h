#pragma once

#include "PlayerSetup.h"

#include <cstddef>
#include <vector>

class UnoGame {
    struct Card {
        int color;
        int value;
    };

    struct Player {
        bool human;
        std::vector<Card> hand;
    };

    std::vector<Player> players;
    std::vector<Card> drawPile;
    std::vector<Card> discardPile;
    std::size_t currentPlayer = 0;
    int direction = 1;
    int activeColor = 0;
    int pendingDraw = 0;
    std::size_t penaltySource = 0;
    bool pendingWildDrawFour = false;
    bool lastWildDrawFourWasIllegal = false;
    bool quitRequested = false;

    void createDeck();
    Card drawCard();
    bool canPlay(const Card& card) const;
    bool hasColor(std::size_t player, int color) const;
    void printTurn() const;
    void playTurn();
    void chooseWildColor();
    void advance(std::size_t count = 1);
    void applyCard(Card card);

public:
    void prepare(const PlayerSetup& playerSetup);
    void play();
};
