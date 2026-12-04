#include "Deck.h"


void Deck::prepare() {
    const std::vector<CardColor> colors{ CardColor::ACORN, CardColor::BELL, CardColor::HEART, CardColor::LEAF };

    for (size_t i = 7; i <= 14; ++i) {
        for (CardColor color : colors) {
            available.push_back(Card(color, i));
        }
    }
}

void Deck::shuffle() {
    // shuffling strategy taken from https://stackoverflow.com/questions/6926433/how-to-shuffle-a-stdvector
    std::shuffle(available.begin(), available.end(), randomGenerator);
}

void Deck::flipDeck() {
    std::cout << "Flipping deck..." << std::endl;
    while (thrown.size() > 1) {
        Card card = thrown[0];
        available.push_back(card);
        thrown.erase(thrown.begin());
    }

    shuffle();
}

Card Deck::getNextCard() {
    if (available.size() == 0) {
        flipDeck();
        // if no cards were flipped, returns a blank card
        if (available.size() == 0) {
            return Card();
        }
    }

    Card card = available.back();
    available.pop_back();
    if (available.size() == 0) {
        flipDeck();
    }
    return card;
}

bool Deck::checkCard(Card& card, CardColor toMatch) {
    if (toMatch == CardColor::NONE) {
        Card topCard = thrown.back();
        if (topCard.getColor() != card.getColor() && topCard.getNumber() != card.getNumber()) {
            std::cout << "Invalid card, please choose another one or take a card" << std::endl;
            return false;
        }
    }
    else {
        if (card.getColor() != toMatch && card.getNumber() != thrown.back().getNumber()) {
            std::cout << "Invalid card, please choose another one or take a card" << std::endl;
            return false;
        }
    }

    return true;

}

bool Deck::throwCard(Card& card, CardColor toMatch) {
    // anything can be put onto empty stack
    if (thrown.size() == 0) {
        thrown.push_back(card);
        return true;
    }
    if (checkCard(card, toMatch)) {
        thrown.push_back(card);
        return true;
    }
    return false;
}