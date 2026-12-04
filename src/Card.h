#pragma once

#include "CardColor.h"
#include <cstddef>
#include <string.h>
#include <iostream>
#include <utility>

/**
 * @brief Represents a card, has its colour and number
 *
 */
class Card {
    CardColor cardColor;
    std::size_t number;

public:
    Card() {
        // default card
        cardColor = CardColor::ACORN;
        number = 0;
    }
    Card(CardColor cc, size_t nbr) : cardColor(cc), number(nbr) {}

    CardColor getColor() const {
        return cardColor;
    }

    std::size_t getNumber() const {
        return number;
    }

    void swap(Card& a);

    bool operator==(const Card& rhs) const {
        return (number == rhs.number && cardColor == rhs.cardColor);
    }

    bool operator==(Card& rhs) {
        return (number == rhs.number && cardColor == rhs.cardColor);
    }

    friend std::ostream& operator<<(std::ostream& out, const Card& self);

};

void swap(Card& a, Card& b);