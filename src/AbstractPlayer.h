#pragma once

#include "Card.h"
#include <vector>

/**
 * @brief Abstract class representing a player (either AI or Human)
 *
 */
class AbstractPlayer {
protected:
    // cards on hand
    std::vector<Card> onHand;
    // player's unique number
    size_t number;
    bool isHuman;
    // card AI player has to match in order to be successful
    Card toMatch;

public:
    AbstractPlayer(size_t number) : number(number) {}

    virtual ~AbstractPlayer() {}

    /**
     * @brief Represents one round played by the player
     * @throws CardNotFound if player chooses to take a card
     * @throws Quit if player chooses to quit the game
     * @return Card chosen card to throw out
     */
    virtual Card playRound() = 0;

    size_t getNumberOfCardsOnHand() const {
        return onHand.size();
    }

    std::vector<Card>& getCards() {
        return onHand;
    }

    void takeCard(const Card& card) {
        onHand.push_back(card);
    }

    /**
     * @brief Finds and removes a card from player's hand, if it is not found, nothing is done
     *
     * @param card card to remove
     */
    void putCard(Card& card) {
        bool found = false;
        auto it = onHand.begin();
        for (; it != onHand.end(); ++it) {
            if (*it == card) {
                found = true;
                break;
            }
        }
        if (!found) return;
        onHand.erase(it);
    }

    size_t getNum() const {
        return number;
    }
    /**
     * @brief Forces the player to find a card with number 7
     * @throws CardNotFound if player chooses to take a card
     * @throws Quit if player chooses to quit the game
     * @return Card chosen card to throw out
     */
    virtual Card findSeven() = 0;

    bool operator==(AbstractPlayer& rhs) {
        return number == rhs.number;
    }

    bool operator==(const AbstractPlayer& rhs) const {
        return number == rhs.number;
    }

    bool getIsHuman() {
        return isHuman;
    }

    bool getIsHuman() const {
        return isHuman;
    }

    void setToMatch(Card card) {
        toMatch = card;
    }

    /**
     * @brief Handles choosing colour after the player has thrown out a Q
     *
     * @return CardColor chosen colour
     */
    virtual CardColor chooseColor() = 0;

};