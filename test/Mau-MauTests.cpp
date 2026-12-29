#include "../src/Game.h"
#include "../src/UnoGame.h"

#include "catch.hpp"


TEST_CASE("Game.h", "[Game]") {
    Game game;
    
    SECTION("Game prepares game correctly") {
        size_t numberOfPlayers = 2;
        bool isAi = false;
        game.prepare(numberOfPlayers, isAi);
        REQUIRE(game.getPlayers().size() == 2);
        for ( AbstractPlayer * player : game.getPlayers() ) {
            REQUIRE(player->getNumberOfCardsOnHand() == 4);
        }
        REQUIRE(game.getDeck().getThrown().size() == 0);
        REQUIRE(game.getDeck().getNumberOfAvailableCards() == 32 - (4*numberOfPlayers));
    }

    SECTION("Game supports a mixed human and AI table") {
        const PlayerSetup setup{true, false, true};
        game.prepare(setup);

        const std::vector<AbstractPlayer*> players = game.getPlayers();
        REQUIRE(players.size() == 3);
        REQUIRE(players[0]->getIsHuman());
        REQUIRE_FALSE(players[1]->getIsHuman());
        REQUIRE(players[2]->getIsHuman());
    }
}

TEST_CASE("Deck.h", "[Deck]") {
    Deck deck;
    const std::vector<CardColor> colors{CardColor::ACORN, CardColor::BELL, CardColor::HEART, CardColor::LEAF};

    SECTION("Deck prepares itself upon creation") {
        REQUIRE(deck.getNumberOfAvailableCards() == 32);
        for (size_t i = 7; i < 14; ++i) {
            for( CardColor color : colors) {
                size_t numberOfOccurences = std::count_if(deck.getAvailableCards().begin(), deck.getAvailableCards().end(), [color, i] (const Card & card) { return card.getColor() == color && card.getNumber() == i;});
                REQUIRE(numberOfOccurences == 1);
            }
        }
    }

    SECTION("Throw throws card if thrown is blank") {
        Card toThrow = Card(CardColor::ACORN, 10);
        REQUIRE(deck.throwCard(toThrow, CardColor::NONE) == true);
    }

    SECTION("Throw throws card if card has the same non-7 number") {
        Card previous = Card(CardColor::ACORN, 10);
        REQUIRE(deck.throwCard(previous, CardColor::NONE));
        Card toThrow = Card(CardColor::BELL, 10);
        REQUIRE(deck.throwCard(toThrow, CardColor::NONE) == true);
    }
    SECTION("Throw throws card if card has the same color") {
        Card previous = Card(CardColor::BELL, 10);
        REQUIRE(deck.throwCard(previous, CardColor::NONE));
        REQUIRE(deck.getLastThrown() == previous);
        Card toThrow = Card(CardColor::BELL, 11);
        REQUIRE(deck.throwCard(toThrow, CardColor::NONE) == true);
    }
    SECTION("Throw refuses to throw a card if it doesn't have same color nor number") {
        Card previous = Card(CardColor::BELL, 11);
        REQUIRE(deck.throwCard(previous, CardColor::NONE));
        Card toThrow = Card(CardColor::ACORN, 8);
        REQUIRE_FALSE(deck.throwCard(toThrow, CardColor::NONE));
    }
}

TEST_CASE("Card color labels", "[Cards]") {
    std::stringstream cards;
    cards << Card(CardColor::HEART, 7) << ", "
        << Card(CardColor::ACORN, 14) << ", "
        << Card(CardColor::LEAF, 12) << ", "
        << Card(CardColor::BELL, 11);

    REQUIRE(cards.str() == "H-7, A-A, L-Q, B-J");
}

TEST_CASE("UNO turn advancement", "[UNO]") {
    SECTION("Skip advances past one player in games of every size") {
        REQUIRE(uno_rules::nextPlayerIndex(0, 2, 1, 2) == 0);
        REQUIRE(uno_rules::nextPlayerIndex(0, 3, 1, 2) == 2);
        REQUIRE(uno_rules::nextPlayerIndex(0, 4, 1, 2) == 2);
    }

    SECTION("Turn advancement follows the current direction") {
        REQUIRE(uno_rules::nextPlayerIndex(0, 3, -1, 1) == 2);
        REQUIRE(uno_rules::nextPlayerIndex(2, 3, -1, 2) == 0);
    }
}

TEST_CASE("HumanPlayer.h", "[Players]") {
    HumanPlayer humanPlayer(1);

    SECTION("Basic information") {
        REQUIRE(humanPlayer.getIsHuman() == true);
        REQUIRE(humanPlayer.getNum() == 1);
        REQUIRE(humanPlayer.getCards().size() == 0);
        HumanPlayer other(1);
        REQUIRE(humanPlayer == other);
        AIPlayer another(1);
        REQUIRE(humanPlayer == another);
        REQUIRE(other == another);
    }
    Card card1(CardColor::ACORN, 8);
    Card card2(CardColor::BELL, 14);
    Card card3(CardColor::HEART, 7);

    

    SECTION("TakeCard takes cards") {
        humanPlayer.takeCard(card1);
        humanPlayer.takeCard(card2);
        humanPlayer.takeCard(card3);

        REQUIRE(humanPlayer.getNumberOfCardsOnHand() == 3);
        REQUIRE(humanPlayer.getCards().at(0) == card1);
        REQUIRE(humanPlayer.getCards().at(1) == card2);
        REQUIRE(humanPlayer.getCards().at(2) == card3);
    }

    SECTION("Q quits game") {
        humanPlayer.takeCard(card1);
        humanPlayer.takeCard(card2);
        humanPlayer.takeCard(card3);
        REQUIRE(humanPlayer.getNumberOfCardsOnHand() == 3);
        std::stringstream o;
        std::stringstream i;
        i << "Q";
        REQUIRE_THROWS_AS(humanPlayer.getInput(o, i), Quit);
    }

    SECTION("T takes a card") {
        humanPlayer.takeCard(card1);
        humanPlayer.takeCard(card2);
        humanPlayer.takeCard(card3);
        REQUIRE(humanPlayer.getNumberOfCardsOnHand() == 3);
        std::stringstream o;
        std::stringstream i;
        i << "T";
        REQUIRE_THROWS_AS(humanPlayer.getInput(o, i), CardNotFound);
    }

    SECTION("Valid number works") {
        humanPlayer.takeCard(card1);
        humanPlayer.takeCard(card2);
        humanPlayer.takeCard(card3);
        REQUIRE(humanPlayer.getNumberOfCardsOnHand() == 3);
        std::stringstream o;
        std::stringstream i;
        i << "1";
        REQUIRE(humanPlayer.getInput(o, i) == 0);
        REQUIRE(o.str().find("Keys: 1-3 play that card, T take a card, Q quit.") != std::string::npos);
    }

    SECTION("Invalid number waits for a valid one or other action") {
        humanPlayer.takeCard(card1);
        humanPlayer.takeCard(card2);
        humanPlayer.takeCard(card3);
        REQUIRE(humanPlayer.getNumberOfCardsOnHand() == 3);
        std::stringstream o;
        std::stringstream i;
        i << "0\n";
        i << "10\n";
        i << "2";
        REQUIRE(humanPlayer.getInput(o, i) == 1);
    }
}

TEST_CASE("AIPlayer.h", "[Players]") {
    AIPlayer aiPlayer(1);

    Card card1(CardColor::ACORN, 8);
    Card card2(CardColor::BELL, 14);
    Card card3(CardColor::HEART, 7);

    SECTION("AIPlayer chooses a card that is valid") {
        aiPlayer.takeCard(card1);
        aiPlayer.takeCard(card2);
        aiPlayer.takeCard(card3);

        SECTION("AI player chooses by color") {
            Card toMatch(CardColor::ACORN, 9);
            aiPlayer.setToMatch(toMatch);

            REQUIRE(aiPlayer.playRound() == card1);
        }

        SECTION("AI player chooses by number") {
            Card toMatch(CardColor::LEAF, 8);
            aiPlayer.setToMatch(toMatch);
            REQUIRE(aiPlayer.playRound() == card1);
        }

        SECTION("No match found") {
            Card toMatch(CardColor::LEAF, 9);
            aiPlayer.setToMatch(toMatch);
            REQUIRE_THROWS_AS(aiPlayer.playRound(), CardNotFound);
        }
    }

    SECTION("AI player has to play a 7") {
        SECTION("Seven is in hand") {
            aiPlayer.takeCard(card1);
            aiPlayer.takeCard(card2);
            aiPlayer.takeCard(card3);

            REQUIRE(aiPlayer.findSeven() == card3);
        }
        SECTION("Seven is not in hand") {
            aiPlayer.takeCard(card1);
            aiPlayer.takeCard(card2);

            REQUIRE_THROWS_AS(aiPlayer.findSeven(), CardNotFound);
        }
    }
}