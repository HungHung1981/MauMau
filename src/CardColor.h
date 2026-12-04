#pragma once

#include <iosfwd>

/**
 * @brief Represents colours each card can have. "NONE" is only for purposes of custom colours set by Q in Game.h
 *
 */
enum class CardColor {
    // colors taken from https://en.wikipedia.org/wiki/German-suited_playing_cards
    HEART, ACORN, LEAF, BELL, NONE
};

std::ostream& operator<<(std::ostream& out, CardColor color);