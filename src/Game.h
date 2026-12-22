#pragma once

#include <vector>
#include <stdlib.h>
#include "Deck.h"
#include "AbstractPlayer.h"
#include "HumanPlayer.h"
#include "AIPlayer.h"
#include "PlayerSetup.h"

// chooses the right argument for system() call to clear the console
#if defined(_WIN32)
#define clr "cls"
#elif defined(__linux__)
#define clr "clear"
#endif

/**
 * @brief Represents the whole game that controls the flow
 *
 */
class Game {
    // has Deck and players
    Deck gameDeck;
    std::vector<AbstractPlayer*> players;

    bool finished = false;
    // index of player that is on turn
    size_t playerOnTurn = 0;
    // if a 7 has been thrown, keeps track of how many cards the player will have to take
    size_t cardsToTake = 0;
    // invalidates a 7 if a player took cards for it
    bool isSevenInvalid = false;
    // invalidates an Ace if a player already skipped turn
    bool isAceInvalid = false;
    // keeps track of chosen colours by Q
    CardColor specialColor = CardColor::NONE;

    /**
     * @brief Plays a round with a player, including all information printing etc
     *
     * @param player player who is on turn
     */
    void playRound(AbstractPlayer& player);

    /**
     * @brief Handles if a 7 has been thrown
     *
     * @param player player who is on turn
     * @return true if player took cards and the 7 has been invalidated
     * @return false if player played a 7 and the 7 is still valid
     */
    bool handleSeven(AbstractPlayer& player);

    /**
     * @brief Prints player's info (cards on hand, opponents etc.)
     *
     * @param onTurn player who is on turn
     */
    void printPlayerInfo(AbstractPlayer& onTurn);

    /**
     * @brief Prints game info at the beginning of each round
     *
     */
    void printGameInfo();

public:

    bool isFinished() {
        return finished;
    }

    ~Game() {
        for (AbstractPlayer* player : players) {
            delete player;
        }
    }

    /**
     * @brief Prepares the game for play
     *
     * @param numOfPlayers number of players
     * @param isAI whether to include AI players
     */
    void prepare(const size_t& numOfPlayers, const bool& isAI);

    /**
     * @brief Prepares the game with an explicit human/AI choice for each seat
     *
     * @param humanPlayers true for a human-controlled seat, false for AI
     */
    void prepare(const PlayerSetup& humanPlayers);

    /**
     * @brief Main game loop
     *
     */
    void play();

    // methods that will be used only for testing purposes
    std::vector<AbstractPlayer*> getPlayers() {
        return players;
    }

    Deck getDeck() {
        return gameDeck;
    }


};