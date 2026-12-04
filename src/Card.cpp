#include "Card.h"

#include <iostream>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <unistd.h>
#endif

namespace {

char getColorLabel(CardColor color) {
    switch (color) {
    case CardColor::HEART: return 'H';
    case CardColor::ACORN: return 'A';
    case CardColor::LEAF: return 'L';
    case CardColor::BELL: return 'B';
    default: return '?';
    }
}

#if defined(_WIN32)
WORD getConsoleColor(CardColor color) {
    switch (color) {
    case CardColor::HEART: return FOREGROUND_RED | FOREGROUND_INTENSITY;
    case CardColor::ACORN: return FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    case CardColor::LEAF: return FOREGROUND_BLUE | FOREGROUND_INTENSITY;
    case CardColor::BELL: return FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    default: return 0;
    }
}
#else
const char* getAnsiColor(CardColor color) {
    switch (color) {
    case CardColor::HEART: return "\033[91m";
    case CardColor::ACORN: return "\033[92m";
    case CardColor::LEAF: return "\033[94m";
    case CardColor::BELL: return "\033[93m";
    default: return "";
    }
}
#endif

}

std::ostream& operator<<(std::ostream& out, CardColor color) {
    const char label = getColorLabel(color);
    if (&out != &std::cout) {
        out << label;
        return out;
    }

#if defined(_WIN32)
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO currentAttributes;
    const WORD colorAttributes = getConsoleColor(color);
    if (colorAttributes != 0 &&
        console != INVALID_HANDLE_VALUE &&
        GetConsoleScreenBufferInfo(console, &currentAttributes) &&
        SetConsoleTextAttribute(
            console,
            (currentAttributes.wAttributes & 0xF0) | colorAttributes)) {
        out << label;
        out.flush();
        SetConsoleTextAttribute(console, currentAttributes.wAttributes);
        return out;
    }
#else
    if (isatty(STDOUT_FILENO)) {
        out << getAnsiColor(color) << label << "\033[0m";
        return out;
    }
#endif

    out << label;
    return out;
}

void swap(Card& a, Card& b) {
    a.swap(b);
}

void Card::swap(Card& rhs) {
    std::swap(cardColor, rhs.cardColor);
    std::swap(number, rhs.number);
}

std::ostream& operator<<(std::ostream& out, const Card& self) {
    char toDisplay = '\0';
    switch (self.getNumber()) {
    case 11: toDisplay = 'J';
        break;
    case 12: toDisplay = 'Q';
        break;
    case 13: toDisplay = 'K';
        break;
    case 14: toDisplay = 'A';
        break;
    }
    if (toDisplay != '\0') {
        out << self.getColor() << '-' << toDisplay;
    }
    else {
        out << self.getColor() << '-' << self.getNumber();
    }
    return out;
}