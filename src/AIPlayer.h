#pragma once

#include <chrono>
#include <thread>

#include "AbstractPlayer.h"

/**
 * @brief Represents a player controlled by computer
 *
 */
class AIPlayer : public AbstractPlayer {

    // random generator used for choosing random colour
    std::default_random_engine randomGenerator = std::default_random_engine(std::random_device()());


public:
    AIPlayer(size_t number) : AbstractPlayer(number) {
        isHuman = false;
    }
    ~AIPlayer() {}

    Card playRound() override {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        // find first valid card
        for (Card card : onHand) {
            if (card.getNumber() == toMatch.getNumber() || card.getColor() == toMatch.getColor()) {
                return card;
            }
        }
        // if not found, take a card
        throw CardNotFound();
    }

    Card findSeven() override {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        for (Card card : onHand) {
            // return first matching 7
            if (card.getNumber() == 7) {
                return card;
            }
        }
        // if not found, take a card
        throw CardNotFound();
    }

    CardColor chooseColor() override {
        std::vector<CardColor> colors = { CardColor::ACORN, CardColor::BELL, CardColor::HEART, CardColor::LEAF };
        std::shuffle(colors.begin(), colors.end(), randomGenerator);
        return colors.front();
    }

};