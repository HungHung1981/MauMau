#pragma once

#include "PlayerSetup.h"

#include <cstddef>
#include <vector>

namespace uno_rules {

inline std::size_t nextPlayerIndex(
    std::size_t currentPlayer,
    std::size_t playerCount,
    int direction,
    std::size_t steps) {
    if (playerCount == 0) return 0;
    std::size_t next = currentPlayer;
    for (std::size_t i = 0; i < steps; ++i) {
        if (direction >= 0) {
            next = (next + 1) % playerCount;
        } else {
            next = (next + playerCount - 1) % playerCount;
        }
    }
    return next;
}

}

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
