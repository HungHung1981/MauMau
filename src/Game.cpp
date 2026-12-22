#include "Game.h"
#include "../except/CardNotFound.h"

void Game::prepare(const size_t& numOfPlayers, const bool& isAI) {
    PlayerSetup humanPlayers(numOfPlayers, !isAI);
    if (isAI && !humanPlayers.empty()) {
        humanPlayers[0] = true;
    }
    prepare(humanPlayers);
}

void Game::prepare(const PlayerSetup& humanPlayers) {
    // create a deck and first player that is always human
    gameDeck = Deck();
    for (size_t i = 0; i < humanPlayers.size(); ++i) {
        if (humanPlayers[i]) {
            players.push_back(new HumanPlayer(i + 1));
        } else {
            players.push_back(new AIPlayer(i + 1));
        }
    }

    gameDeck.shuffle();
    // give cards to players
    for (AbstractPlayer* player : players) {
        for (size_t i = 0; i < 4; ++i) {
            player->takeCard(gameDeck.getNextCard());
        }
    }
    system(clr);
}

void Game::play() {
    // first player
    AbstractPlayer* onTurn = players[0];
    while (!finished) {
        onTurn = players[playerOnTurn];
        try {
            if (onTurn->getIsHuman()) {
                system(clr);
                std::cout << "Pass the game to Player " << onTurn->getNum()
                    << " and press Enter when ready." << std::endl;
                std::string ready;
                std::getline(std::cin >> std::ws, ready);
            }
            playRound(*onTurn);
        }
        catch (const Quit& e) {
            return;
        }

        // if player threw out all cards
        if (onTurn->getCards().size() == 0) {
            finished = true;
        }
        else {
            // continue
            ++playerOnTurn;
            playerOnTurn = playerOnTurn % players.size();

            system(clr);
        }
    }

    // if game is won
    std::cout << "Congratulations! Player " << onTurn->getNum() << " has won!" << std::endl;
}

bool Game::handleSeven(AbstractPlayer& player) {
    try {
        bool correctCard = false;
        Card foundCard;
        while (!correctCard) {
            // player tries to find a seven or takes a card (throws CardNotFound)
            foundCard = player.findSeven();
            if (foundCard.getNumber() != 7) {
                std::cout << "Invalid card, please choose another one or take a card" << std::endl;
                continue;
            }
            correctCard = gameDeck.throwCard(foundCard, specialColor);
        }
        player.putCard(foundCard);
        return false;

    }
    catch (const CardNotFound& e) {
        for (size_t i = 0; i < cardsToTake; ++i) {
            // if no more cards can be taken
            if (gameDeck.getNumberOfAvailableCards() == 0) {
                gameDeck.flipDeck();
                // if flipping didn't help, just stop taking cards
                if (gameDeck.getNumberOfAvailableCards() == 0) {
                    std::cout << "No more cards to take" << std::endl;
                    break;
                }
            }
            // else just take cards
            Card topCard = gameDeck.getNextCard();
            player.takeCard(topCard);
        }
        cardsToTake = 0;
        return true;
    }
}


void Game::playRound(AbstractPlayer& player) {
    Card topCard = gameDeck.getLastThrown();
    printGameInfo();

    if (!isAceInvalid && topCard.getNumber() == 14) {
        std::cout << "Player " << player.getNum() << " skips their turn." << std::endl;
        // wait for 1 second so the info is not completely lost when clearing the console
        std::this_thread::sleep_for(std::chrono::seconds(1));
        isAceInvalid = true;
        return;
    }

    printPlayerInfo(player);

    // if a 7 has been played, remind the player they need to match it
    if (!isSevenInvalid && topCard.getNumber() == 7) {
        cardsToTake += 2;
        std::cout << "\033[1;35mYou need to play a 7 or you will take " << cardsToTake << " cards\033[0m" << std::endl;
        isSevenInvalid = handleSeven(player);
        return;
    }

    try {
        bool correctCard = false;
        Card foundCard;
        // handles setting ToMatch card to a player based on if Q has been played or not
        if (specialColor != CardColor::NONE) {
            player.setToMatch(Card(specialColor, topCard.getNumber()));
        }
        else {
            player.setToMatch(topCard);
        }
        while (!correctCard) {
            try {
                foundCard = player.playRound();
            }
            catch (const CardNotFound& e) {
                // if no cards are available
                if (gameDeck.getNumberOfAvailableCards() == 0) {
                    gameDeck.flipDeck();
                    // and flipping didn't help
                    if (gameDeck.getNumberOfAvailableCards() == 0) {
                        // player cannot take a card, they need to play one
                        std::cout << "No cards available, please play one" << std::endl;
                        correctCard = false;
                        continue;
                    }

                }
                // if a card can be taken
                throw CardNotFound();
            }
            // else check if card can be played
            correctCard = gameDeck.throwCard(foundCard, specialColor);
        }
        // loop ended, card can be played

        // if Q was set, it is now unset 
        if (specialColor != CardColor::NONE) {
            specialColor = CardColor::NONE;
        }
        // if Ace or 7 has been played, make them valid
        if (foundCard.getNumber() == 7) {
            isSevenInvalid = false;
        }
        if (foundCard.getNumber() == 14) {
            isAceInvalid = false;
        }
        // if Q was played, let player choose colour
        if (foundCard.getNumber() == 12) {
            specialColor = player.chooseColor();
        }
        // finally, put the card
        player.putCard(foundCard);
        return;

    }
    catch (const CardNotFound& e) {
        // take card
        Card topCard = gameDeck.getNextCard();
        player.takeCard(topCard);
        return;
    }

}

void Game::printGameInfo() {
    Card topCard = gameDeck.getLastThrown();
    std::cout << "Card colors: H hearts (red), A acorns (green), "
        << "L leaves (blue), B bells (yellow)." << std::endl;

    // at first round, no cards have been thrown yet, there's nothing to print
    if (topCard.getNumber() != 0) {
        std::cout << "Top card: " << std::endl;
        std::cout << topCard << std::endl;
    }
    // if a Q has been played, players need to know they have to match a different colour
    if (specialColor != CardColor::NONE) {
        std::cout << "Color to match: " << specialColor << std::endl;
    }

    std::cout << "Size of stock: " << gameDeck.getNumberOfAvailableCards() << std::endl;
}

void Game::printPlayerInfo(AbstractPlayer& onTurn) {
    if (!onTurn.getIsHuman()) {
        std::cout << "[AI] ";
    }
    std::cout << "Player " << onTurn.getNum() << " on turn." << std::endl;
    // print info about other players
    std::cout << "Other players: " << std::endl;
    for (const AbstractPlayer* player : players) {
        if (*player == onTurn) {
            continue;
        }
        if (!player->getIsHuman()) {
            std::cout << "[AI] ";
        }
        std::cout << "Player " << player->getNum() << " has \033[1;36m" << player->getNumberOfCardsOnHand() << "\033[0m cards" << std::endl;
    }
    if (!onTurn.getIsHuman()) {
        return;
    }
    std::cout << "Your cards: " << std::endl;
    bool isFirst = true;
    for (Card card : onTurn.getCards()) {
        if (isFirst) {
            std::cout << card;
            isFirst = false;
        }
        else {
            std::cout << ", " << card;
        }
    }
    std::cout << std::endl;
}