#pragma once

#include "AbstractPlayer.h"
#include "../except/Quit.h"
#include "../except/CardNotFound.h"

/**
 * @brief Represents a player controlled by a human
 *
 */
class HumanPlayer : public AbstractPlayer {


public:
    HumanPlayer(size_t number) : AbstractPlayer(number) {
        isHuman = true;
    }
    ~HumanPlayer() {}

    Card playRound() override {
        int cardIndex = getInput(std::cout, std::cin);
        return getCards().at(cardIndex);
    }

    /**
     * @brief Handles input by player, is public for testing purposes
     *
     * @param out ostream to write instructions into
     * @param in istream to retrieve input from
     * @throws CardNotFound if player chooses to take a card
     * @throws Quit if player chooses to quit the game
     * @return int index of card the player has chosen
     */
    int getInput(std::ostream& out, std::istream& in) {
        out << "Keys: 1-" << getNumberOfCardsOnHand()
            << " play that card, T take a card, Q quit." << std::endl;
        out << "Choose a card to play, take a card, or quit:" << std::endl;
        std::string decision;
        while (true) {
            in >> decision;
            int cardIndex = 0;
            try {
                // try to parse the string
                cardIndex = std::stoi(decision) - 1;
            }
            catch (const std::invalid_argument& e) {
                switch (decision[0]) {
                case 'q':
                case 'Q': {
                    out << "Quitting..." << std::endl;
                    throw Quit();
                }
                case 't':
                case 'T': {
                    out << "Player " << getNum() << " took a card" << std::endl;
                    throw CardNotFound();
                }
                default: {
                    out << "Invalid choice" << std::endl;
                    continue;
                }
                }
            }

            if (cardIndex < 0 || (size_t)cardIndex >= getNumberOfCardsOnHand()) {
                out << "Entered number is invalid" << std::endl;
                continue;
            }
            return cardIndex;
        }
    }


    Card findSeven() override {
        return playRound();
    }

    CardColor chooseColor() override {
        std::cout << "Keys: H hearts (red), A acorns (green), L leaves (blue), B bells (yellow)." << std::endl;
        std::cout << "Choose a color:" << std::endl;
        while (true) {
            std::string in;
            std::cin >> in;
            switch (in.at(0)) {
            case 'H':
            case 'h': {
                return CardColor::HEART;
            }
            case 'A':
            case 'a': {
                return CardColor::ACORN;
            }
            case 'L':
            case 'l': {
                return CardColor::LEAF;
            }
            case 'B':
            case 'b': {
                return CardColor::BELL;
            }
            default: {
                std::cout << "Invalid choice, please type in H, A, L, or B" << std::endl;
            }
            }
        }
    }
};
