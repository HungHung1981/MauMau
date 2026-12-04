#pragma once

#include <vector>
#include <random>
#include <algorithm>
#include "Card.h"

/**
 * @brief Represents a deck of cards. Is split into stack of thrown cards and those that are available to take
 *
 */
class Deck {

    std::vector<Card> thrown;
    std::vector<Card> available;

    std::default_random_engine randomGenerator = std::default_random_engine(std::random_device()());


    /**
     * @brief Prepares the deck before game
     *
     */
    void prepare();


public:
    Deck() {
        prepare();
    }

    /**
     * @brief Shuffles the deck
     *
     */
    void shuffle();

    /**
     * @brief Tries to put all but one card from thrown stack to available stack
     *
     */
    void flipDeck();


    std::vector<Card>& getThrown() {
        return thrown;
    }

    /**
     * @brief Get next Card from Available stack
     *
     * @return Card that was on the top of the deck
     */
    Card getNextCard();

    /**
     * @brief Checks if a Card can be thrown on another card (toMatch)
     *
     * @param card Card to check
     * @param toMatch CardColor to match
     * @return true if it can be thrown on it
     * @return false if not
     */
    bool checkCard(Card& card, CardColor toMatch);

    /**
     * @brief Checks if a Card can be thrown on another and if yes, throws it
     *
     * @param card Card to throw
     * @param toMatch CardColor the previous card has
     * @return true if it was thrown
     * @return false if it was not thrown
     */
    bool throwCard(Card& card, CardColor toMatch);

    Card getLastThrown() {
        if (thrown.size() == 0) return Card();
        return thrown.back();
    }

    // methods for testing purposes
    size_t getNumberOfAvailableCards() {
        return available.size();
    }
    std::vector<Card>& getAvailableCards() {
        return available;
    }
};