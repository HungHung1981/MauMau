#include "UnoGame.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <random>
#include <string>

namespace {

const char* colorName(int color) {
    switch (color) {
    case 0: return "red";
    case 1: return "green";
    case 2: return "blue";
    case 3: return "yellow";
    default: return "wild";
    }
}

char colorLetter(int color) {
    switch (color) {
    case 0: return 'R';
    case 1: return 'G';
    case 2: return 'B';
    case 3: return 'Y';
    default: return 'W';
    }
}

std::string cardName(int value) {
    if (value >= 0 && value <= 9) return std::to_string(value);
    switch (value) {
    case 10: return "Skip";
    case 11: return "Reverse";
    case 12: return "+2";
    case 13: return "Wild";
    case 14: return "Wild+4";
    default: return "?";
    }
}

std::string cardLabel(int color, int value) {
    if (color == 4) return value == 14 ? "W+4" : "W";
    return std::string(1, colorLetter(color)) + "-" + cardName(value);
}

}

void UnoGame::createDeck() {
    drawPile.clear();
    for (int color = 0; color < 4; ++color) {
        drawPile.push_back(Card{color, 0});
        for (int value = 1; value <= 12; ++value) {
            drawPile.push_back(Card{color, value});
            drawPile.push_back(Card{color, value});
        }
    }
    for (int i = 0; i < 4; ++i) {
        drawPile.push_back(Card{4, 13});
        drawPile.push_back(Card{4, 14});
    }
    std::default_random_engine randomGenerator(std::random_device{}());
    std::shuffle(drawPile.begin(), drawPile.end(), randomGenerator);
}

UnoGame::Card UnoGame::drawCard() {
    if (drawPile.empty() && discardPile.size() > 1) {
        Card top = discardPile.back();
        discardPile.pop_back();
        drawPile.swap(discardPile);
        discardPile.push_back(top);
        std::default_random_engine randomGenerator(std::random_device{}());
        std::shuffle(drawPile.begin(), drawPile.end(), randomGenerator);
    }
    if (drawPile.empty()) return Card{4, -1};
    Card card = drawPile.back();
    drawPile.pop_back();
    return card;
}

bool UnoGame::canPlay(const Card& card) const {
    if (card.value == 13) return true;
    if (card.value == 14) return !hasColor(currentPlayer, activeColor);
    return card.color == activeColor ||
        (!discardPile.empty() && card.value == discardPile.back().value);
}

bool UnoGame::hasColor(std::size_t player, int color) const {
    for (const Card& card : players[player].hand) {
        if (card.color == color && card.value < 13) return true;
    }
    return false;
}

void UnoGame::prepare(const PlayerSetup& playerSetup) {
    players.clear();
    players.reserve(playerSetup.size());
    for (bool human : playerSetup) {
        players.push_back(Player{human, std::vector<Card>()});
    }
    createDeck();
    discardPile.clear();
    currentPlayer = 0;
    direction = 1;
    activeColor = 0;
    pendingDraw = 0;
    pendingWildDrawFour = false;
    lastWildDrawFourWasIllegal = false;
    quitRequested = false;

    for (Player& player : players) {
        for (int i = 0; i < 7; ++i) {
            player.hand.push_back(drawCard());
        }
    }
    Card firstCard = drawCard();
    while (firstCard.value >= 10) {
        drawPile.insert(drawPile.begin(), firstCard);
        firstCard = drawCard();
    }
    activeColor = firstCard.color;
    discardPile.push_back(firstCard);
}

void UnoGame::printTurn() const {
    const Player& player = players[currentPlayer];
    std::cout << "\nUNO - Player " << currentPlayer + 1
        << (player.human ? " (Human)" : " (AI)") << "'s turn.\n";
    std::cout << "Top card: " << cardLabel(discardPile.back().color, discardPile.back().value)
        << " | Color to match: " << colorName(activeColor) << "\n";
    for (std::size_t i = 0; i < players.size(); ++i) {
        if (i != currentPlayer) {
            std::cout << "Player " << i + 1 << ": " << players[i].hand.size() << " cards\n";
        }
    }
    if (!player.human) return;
    std::cout << "Your hand: ";
    for (std::size_t i = 0; i < player.hand.size(); ++i) {
        std::cout << (i + 1) << "=" << cardLabel(player.hand[i].color, player.hand[i].value) << "  ";
    }
    std::cout << "\n";
}

void UnoGame::chooseWildColor() {
    Player& player = players[currentPlayer];
    if (!player.human) {
        int counts[4] = {0, 0, 0, 0};
        for (const Card& card : player.hand) {
            if (card.color < 4) ++counts[card.color];
        }
        activeColor = static_cast<int>(std::max_element(counts, counts + 4) - counts);
        std::cout << "AI chose " << colorName(activeColor) << ".\n";
        return;
    }
    while (true) {
        std::cout << "Choose color: R red, G green, B blue, Y yellow: ";
        std::string input;
        if (!(std::cin >> input)) return;
        const char choice = static_cast<char>(std::toupper(static_cast<unsigned char>(input[0])));
        if (choice == 'R') activeColor = 0;
        else if (choice == 'G') activeColor = 1;
        else if (choice == 'B') activeColor = 2;
        else if (choice == 'Y') activeColor = 3;
        else {
            std::cout << "Please enter R, G, B, or Y.\n";
            continue;
        }
        return;
    }
}

void UnoGame::advance(std::size_t count) {
    const int size = static_cast<int>(players.size());
    int next = static_cast<int>(currentPlayer);
    for (std::size_t i = 0; i < count; ++i) {
        next = (next + direction + size) % size;
    }
    currentPlayer = static_cast<std::size_t>(next);
}

void UnoGame::applyCard(Card card) {
    const int value = card.value;
    const std::size_t source = currentPlayer;
    const int previousColor = activeColor;
    lastWildDrawFourWasIllegal = value == 14 && hasColor(source, previousColor);
    players[source].hand.erase(
        std::find_if(players[source].hand.begin(), players[source].hand.end(),
            [&card](const Card& held) { return held.color == card.color && held.value == card.value; }));
    discardPile.push_back(card);
    if (players[source].hand.size() == 1) {
        std::cout << "Player " << source + 1 << " calls UNO!\n";
    }

    if (card.color < 4) activeColor = card.color;
    if (value == 13 || value == 14) chooseWildColor();

    if (value == 10) {
        advance(players.size() == 2 ? 2 : 1);
        return;
    }
    if (value == 11) {
        direction = -direction;
        advance(players.size() == 2 ? 2 : 1);
        return;
    }
    if (value == 12) {
        pendingDraw = 2;
        pendingWildDrawFour = false;
        advance();
        return;
    }
    if (value == 14) {
        pendingDraw = 4;
        pendingWildDrawFour = true;
        penaltySource = source;
        advance();
        return;
    }
    advance();
}

void UnoGame::playTurn() {
    Player& player = players[currentPlayer];
    printTurn();

    if (pendingDraw > 0) {
        if (pendingWildDrawFour) {
            bool challenge = false;
            if (player.human) {
                while (true) {
                    std::cout << "Actions: C challenge the Wild+4, D accept and draw "
                        << pendingDraw << " cards: ";
                    std::string input;
                    if (!(std::cin >> input)) return;
                    if (!input.empty() && (input[0] == 'C' || input[0] == 'c')) {
                        challenge = true;
                        break;
                    }
                    if (!input.empty() && (input[0] == 'D' || input[0] == 'd')) break;
                    if (!input.empty() && (input[0] == 'Q' || input[0] == 'q')) {
                        quitRequested = true;
                        return;
                    }
                    std::cout << "Enter C, D, or Q.\n";
                }
            } else {
                challenge = lastWildDrawFourWasIllegal;
                std::cout << "AI " << (challenge ? "challenges" : "accepts")
                    << " the Wild+4.\n";
            }
            if (challenge && lastWildDrawFourWasIllegal) {
                for (int i = 0; i < 4; ++i) players[penaltySource].hand.push_back(drawCard());
                std::cout << "Challenge succeeded; Player " << penaltySource + 1
                    << " draws 4 cards.\n";
                pendingDraw = 0;
                pendingWildDrawFour = false;
                return;
            }
            const int amount = pendingDraw + (challenge ? 2 : 0);
            for (int i = 0; i < amount; ++i) player.hand.push_back(drawCard());
            std::cout << "Player " << currentPlayer + 1 << " draws " << amount
                << " cards and misses the turn.\n";
            pendingDraw = 0;
            pendingWildDrawFour = false;
            advance();
            return;
        }

        for (int i = 0; i < pendingDraw; ++i) player.hand.push_back(drawCard());
        std::cout << "Player " << currentPlayer + 1 << " draws " << pendingDraw
            << " cards and misses the turn.\n";
        pendingDraw = 0;
        advance();
        return;
    }

    if (!player.human) {
        std::size_t selected = player.hand.size();
        int bestScore = -1;
        for (std::size_t i = 0; i < player.hand.size(); ++i) {
            const Card& card = player.hand[i];
            if (!canPlay(card)) continue;
            const int score = card.value >= 10 ? card.value : 0;
            if (score > bestScore) {
                selected = i;
                bestScore = score;
            }
        }
        if (selected == player.hand.size()) {
            Card card = drawCard();
            if (card.value >= 0) player.hand.push_back(card);
            if (card.value < 0 || !canPlay(card)) {
                std::cout << "AI Player " << currentPlayer + 1 << " draws a card.\n";
                advance();
                return;
            }
            std::cout << "AI Player " << currentPlayer + 1 << " draws and plays "
                << cardLabel(card.color, card.value) << ".\n";
            applyCard(card);
            return;
        }
        const Card selectedCard = player.hand[selected];
        std::cout << "AI Player " << currentPlayer + 1 << " plays "
            << cardLabel(selectedCard.color, selectedCard.value) << ".\n";
        applyCard(selectedCard);
        return;
    }

    while (true) {
        std::cout << "Actions: enter a playable card number, D draw one card, Q quit: ";
        std::string input;
        if (!(std::cin >> input)) return;
        if (!input.empty() && (input[0] == 'Q' || input[0] == 'q')) {
            quitRequested = true;
            return;
        }
        if (!input.empty() && (input[0] == 'D' || input[0] == 'd')) {
            Card card = drawCard();
            if (card.value < 0) {
                std::cout << "No cards are available to draw.\n";
                advance();
                return;
            }
            player.hand.push_back(card);
            std::cout << "You drew " << cardLabel(card.color, card.value) << ".\n";
            if (!canPlay(card)) {
                advance();
                return;
            }
            while (true) {
                std::cout << "Play the drawn card? Y yes, N end turn: ";
                if (!(std::cin >> input)) return;
                if (!input.empty() && (input[0] == 'Y' || input[0] == 'y')) {
                    applyCard(card);
                    return;
                }
                if (!input.empty() && (input[0] == 'N' || input[0] == 'n')) {
                    advance();
                    return;
                }
                std::cout << "Please enter Y or N.\n";
            }
        }

        try {
            const std::size_t index = static_cast<std::size_t>(std::stoul(input) - 1);
            if (index >= player.hand.size() || !canPlay(player.hand[index])) {
                std::cout << "That card cannot be played. Try another action.\n";
                continue;
            }
            applyCard(player.hand[index]);
            return;
        } catch (const std::exception&) {
            std::cout << "Enter a card number, D, or Q.\n";
        }
    }
}

void UnoGame::play() {
    if (players.size() < 2) {
        std::cout << "UNO needs at least two players.\n";
        return;
    }
    std::cout << "UNO: match the color or number. Skip, Reverse, +2, Wild, and Wild+4 have special effects.\n"
        << "Wild+4 may be challenged. Draw cards do not stack. Call UNO automatically when one card remains.\n";
    while (true) {
        if (players[currentPlayer].human) {
            std::cout << "Pass the game to Player " << currentPlayer + 1
                << " and press Enter when ready. Previous plays remain above: ";
            std::string ready;
            if (!std::getline(std::cin >> std::ws, ready)) return;
        }
        playTurn();
        if (quitRequested) {
            std::cout << "Quitting UNO.\n";
            return;
        }
        for (std::size_t i = 0; i < players.size(); ++i) {
            if (players[i].hand.empty()) {
                std::cout << "Player " << i + 1 << " wins UNO!\n";
                return;
            }
        }
        if (!std::cin) return;
    }
}
