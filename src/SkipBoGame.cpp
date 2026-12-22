#include "SkipBoGame.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <random>
#include <string>

namespace {

std::string valueName(int value) {
    return value == 0 ? "S" : std::to_string(value);
}

bool parsePile(const std::string& input, char prefix, int& index, char maximum = '4') {
    if (input.size() != 2 ||
        std::toupper(static_cast<unsigned char>(input[0])) != prefix ||
        input[1] < '1' || input[1] > maximum) {
        return false;
    }
    index = input[1] - '1';
    return true;
}

}

void SkipBoGame::createDeck() {
    drawPile.clear();
    drawPile.reserve(162);
    for (int value = 1; value <= 12; ++value) {
        for (int copy = 0; copy < 12; ++copy) {
            drawPile.push_back(value);
        }
    }
    for (int i = 0; i < 18; ++i) {
        drawPile.push_back(0);
    }
    std::default_random_engine randomGenerator(std::random_device{}());
    std::shuffle(drawPile.begin(), drawPile.end(), randomGenerator);
}

int SkipBoGame::drawCard() {
    if (drawPile.empty()) return -1;
    int card = drawPile.back();
    drawPile.pop_back();
    return card;
}

void SkipBoGame::refillHand(Player& player) {
    while (player.hand.size() < 5) {
        const int card = drawCard();
        if (card < 0) break;
        player.hand.push_back(card);
    }
}

void SkipBoGame::prepare(const PlayerSetup& playerSetup) {
    players.clear();
    players.reserve(playerSetup.size());
    createDeck();
    const std::size_t stockSize = playerSetup.size() > 4 ? 20 : 30;
    for (bool human : playerSetup) {
        Player player;
        player.human = human;
        for (std::size_t i = 0; i < stockSize; ++i) {
            player.stock.push_back(drawCard());
        }
        players.push_back(player);
    }
    for (std::size_t i = 0; i < building.size(); ++i) {
        building[i].clear();
    }
    currentPlayer = 0;
}

void SkipBoGame::printTurn() const {
    const Player& player = players[currentPlayer];
    std::cout << "\nSkip-Bo - Player " << currentPlayer + 1
        << (player.human ? " (Human)" : " (AI)") << "'s turn.\n";
    std::cout << "Your stock: " << player.stock.size();
    if (!player.stock.empty()) std::cout << " (top " << valueName(player.stock.back()) << ")";
    std::cout << "\nBuilding piles: ";
    for (std::size_t i = 0; i < building.size(); ++i) {
        std::cout << "B" << i + 1 << "=";
        if (building[i].empty()) std::cout << "empty (needs 1)";
        else std::cout << valueName(building[i].back()) << " (needs "
            << (building[i].back() == 12 ? 1 : building[i].back() + 1) << ")";
        std::cout << "  ";
    }
    std::cout << "\n";
    for (std::size_t i = 0; i < players.size(); ++i) {
        if (i != currentPlayer) {
            std::cout << "Player " << i + 1 << " stock: " << players[i].stock.size() << "\n";
        }
    }
    if (!player.human) return;
    std::cout << "Hand: ";
    for (std::size_t i = 0; i < player.hand.size(); ++i) {
        std::cout << "H" << i + 1 << "=" << valueName(player.hand[i]) << "  ";
    }
    std::cout << "\nDiscard piles: ";
    for (std::size_t i = 0; i < player.discard.size(); ++i) {
        std::cout << "D" << i + 1 << "=";
        if (player.discard[i].empty()) std::cout << "empty";
        else std::cout << valueName(player.discard[i].back());
        std::cout << "  ";
    }
    std::cout << "\n";
}

bool SkipBoGame::playFrom(Player& player, char source, int index, int buildingIndex) {
    if (buildingIndex < 0 || buildingIndex >= 4) return false;
    std::vector<int>* sourcePile = nullptr;
    if (source == 'S') {
        sourcePile = &player.stock;
    } else if (source == 'H' && index >= 0 &&
        static_cast<std::size_t>(index) < player.hand.size()) {
        sourcePile = &player.hand;
    } else if (source == 'D' && index >= 0 && index < 4 &&
        !player.discard[index].empty()) {
        sourcePile = &player.discard[index];
    } else {
        return false;
    }
    if (sourcePile->empty()) return false;

    const int card = sourcePile->back();
    std::vector<int>& destination = building[buildingIndex];
    const int needed = destination.empty() ? 1 : destination.back() + 1;
    if (needed > 12 || (card != 0 && card != needed)) return false;

    sourcePile->pop_back();
    destination.push_back(needed);
    std::cout << "Player " << currentPlayer + 1 << " plays " << valueName(card)
        << " from " << source;
    if (source != 'S') std::cout << index + 1;
    std::cout << " onto B" << buildingIndex + 1 << ".\n";
    if (destination.back() == 12) {
        destination.clear();
        std::cout << "Building pile B" << buildingIndex + 1
            << " is complete and cleared.\n";
    }
    return true;
}

bool SkipBoGame::findAiPlay(int& source, int& sourceIndex, int& buildingIndex) const {
    const Player& player = players[currentPlayer];
    for (std::size_t pile = 0; pile < building.size(); ++pile) {
        const int needed = building[pile].empty() ? 1 : building[pile].back() + 1;
        if (needed > 12) continue;
        if (!player.stock.empty() &&
            (player.stock.back() == needed || player.stock.back() == 0)) {
            source = 'S';
            sourceIndex = 0;
            buildingIndex = static_cast<int>(pile);
            return true;
        }
    }
    for (std::size_t pile = 0; pile < building.size(); ++pile) {
        const int needed = building[pile].empty() ? 1 : building[pile].back() + 1;
        if (needed > 12) continue;
        for (std::size_t i = 0; i < player.hand.size(); ++i) {
            if (player.hand[i] == needed || player.hand[i] == 0) {
                source = 'H';
                sourceIndex = static_cast<int>(i);
                buildingIndex = static_cast<int>(pile);
                return true;
            }
        }
        for (std::size_t i = 0; i < player.discard.size(); ++i) {
            if (!player.discard[i].empty() &&
                (player.discard[i].back() == needed || player.discard[i].back() == 0)) {
                source = 'D';
                sourceIndex = static_cast<int>(i);
                buildingIndex = static_cast<int>(pile);
                return true;
            }
        }
    }
    return false;
}

void SkipBoGame::play() {
    if (players.size() < 2) {
        std::cout << "Skip-Bo needs at least two players.\n";
        return;
    }
    std::cout << "Skip-Bo: build piles upward from 1 to 12. S is a wild card. "
        << "Empty your stock pile to win.\n";

    while (true) {
        Player& player = players[currentPlayer];
        if (player.human) {
            std::system(
#if defined(_WIN32)
                "cls"
#else
                "clear"
#endif
            );
            std::cout << "Pass the game to Player " << currentPlayer + 1
                << " and press Enter when ready: ";
            std::string ready;
            if (!std::getline(std::cin >> std::ws, ready)) return;
        }
        refillHand(player);
        bool endTurn = false;
        while (!endTurn) {
            if (player.stock.empty()) {
                std::cout << "Player " << currentPlayer + 1 << " wins Skip-Bo!\n";
                return;
            }
            printTurn();
            if (!player.human) {
                int source = 0;
                int sourceIndex = 0;
                int buildingIndex = 0;
                if (findAiPlay(source, sourceIndex, buildingIndex)) {
                    if (playFrom(player, static_cast<char>(source), sourceIndex, buildingIndex) &&
                        player.hand.empty()) {
                        refillHand(player);
                    }
                    continue;
                }
                if (!player.hand.empty()) {
                    const int discardIndex = static_cast<int>(
                        std::max_element(player.hand.begin(), player.hand.end()) - player.hand.begin());
                    const int card = player.hand[discardIndex];
                    player.hand.erase(player.hand.begin() + discardIndex);
                    player.discard[0].push_back(card);
                    std::cout << "AI Player " << currentPlayer + 1 << " ends the turn by discarding "
                        << valueName(card) << " to D1.\n";
                } else {
                    std::cout << "AI Player " << currentPlayer + 1 << " has no card to discard; turn ends.\n";
                }
                endTurn = true;
                continue;
            }

            std::cout << "Actions: S B1-B4 play stock; H1-H5 B1-B4 play hand; "
                << "D1-D4 B1-B4 play discard; X D1 H1-H5 discard/end turn; Q quit.\n"
                << "Examples: H2 B1 to build, or X D3 H4 to discard H4 to D3: ";
            std::string action;
            if (!(std::cin >> action)) return;
            if (!action.empty() && (action[0] == 'Q' || action[0] == 'q')) return;
            if (!action.empty() && (action[0] == 'X' || action[0] == 'x')) {
                if (player.hand.empty()) {
                    endTurn = true;
                    continue;
                }
                std::string discardTarget;
                if (!(std::cin >> discardTarget)) return;
                int pile = 0;
                if (!parsePile(discardTarget, 'D', pile)) {
                    std::cout << "Choose a discard pile from D1 to D4.\n";
                    continue;
                }
                std::cout << "Hand to discard from:\n";
                for (std::size_t i = 0; i < player.hand.size(); ++i) {
                    std::cout << "H" << i + 1 << "=" << valueName(player.hand[i]) << "  ";
                }
                std::cout << "\nEnter the hand card (H1-H" << player.hand.size() << "): ";
                std::string handChoice;
                if (!(std::cin >> handChoice)) return;
                int handIndex = 0;
                if (!parsePile(handChoice, 'H', handIndex, '5') ||
                    static_cast<std::size_t>(handIndex) >= player.hand.size()) {
                    std::cout << "Choose a card currently in your hand.\n";
                    continue;
                }
                const int card = player.hand[handIndex];
                player.hand.erase(player.hand.begin() + handIndex);
                player.discard[pile].push_back(card);
                std::cout << "Discarded " << valueName(card) << " to D" << pile + 1 << ".\n";
                endTurn = true;
                continue;
            }

            std::string target;
            if (!(std::cin >> target)) return;
            int buildingIndex = 0;
            if (!parsePile(target, 'B', buildingIndex)) {
                std::cout << "Choose a building pile from B1 to B4.\n";
                continue;
            }

            char source = static_cast<char>(std::toupper(static_cast<unsigned char>(action[0])));
            if (source == 'S' && action.size() == 1) {
                if (!playFrom(player, source, 0, buildingIndex)) {
                    std::cout << "That stock card cannot go on this building pile.\n";
                }
            } else if (source == 'H') {
                int handIndex = 0;
                if (parsePile(action, 'H', handIndex, '5') &&
                    !playFrom(player, source, handIndex, buildingIndex)) {
                    std::cout << "That hand card cannot go on this building pile.\n";
                } else if (!parsePile(action, 'H', handIndex, '5')) {
                    std::cout << "Choose a hand card from H1 to H5.\n";
                }
            } else if (source == 'D') {
                int discardIndex = 0;
                if (parsePile(action, 'D', discardIndex) &&
                    !playFrom(player, source, discardIndex, buildingIndex)) {
                    std::cout << "That discard card cannot go on this building pile.\n";
                } else if (!parsePile(action, 'D', discardIndex)) {
                    std::cout << "Choose a discard pile from D1 to D4.\n";
                }
            } else {
                std::cout << "Use S, H1-H5, D1-D4, X, or Q.\n";
            }
            if (player.hand.empty()) refillHand(player);
        }
        currentPlayer = (currentPlayer + 1) % players.size();
    }
}
