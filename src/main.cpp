#include <iostream>
#include <string.h>

#include "Game.h"

using namespace std;

/**
 * @brief Sets the game up from arguments and asks the user for clarification
 *
 * @param argc total number of arguments the program was ran with
 * @param argv list of arguments
 * @param numOfPlayers output parameter where discovered number of players is saved
 * @param isAI output parameter where decision if AI will be used is saved
 * @return true if setup is done
 * @return false if 'Q' (quit) was received
 */
bool setupGame(const int& argc, char**& argv, size_t& numOfPlayers, bool& isAI) {
    // documents if isAI was saved through parameters or not
    bool commandFlag = false;

    if (argc > 1) {
        try {
            // parse first argument
            numOfPlayers = stoi(argv[1]);
            if (numOfPlayers < 2 || numOfPlayers > 6) throw invalid_argument("");
        }
        catch (const invalid_argument& e) {
            cout << "Invalid number of players in argument" << endl;
            numOfPlayers = 0;
        }
        // parse second argument
        if (argc == 3) {
            isAI = (strcmp(argv[2], "AI") == 0 || strcmp(argv[2], "ai") == 0);
            commandFlag = true;
        }
    }
    while (numOfPlayers == 0) {
        cout << "How many players want to play? [2 - 6]" << endl;
        string ans;
        cin >> ans;

        try {
            numOfPlayers = stoi(ans);
            if (numOfPlayers < 2 || numOfPlayers > 6) {
                throw invalid_argument("");
            }
            break;
        }
        catch (invalid_argument& e) {
            if (ans == "q" || ans == "Q") {
                return false;
            }
            cout << "Invalid number. Please type in a valid number" << endl;
            numOfPlayers = 0;
        }
    }
    // if AI choice could not be resolved through parameters
    if (!commandFlag) {
        while (true) {
            cout << "Do you wish to play against AI?" << endl;
            string ans;
            cin >> ans;

            if (ans == "yes" || ans == "y" || ans == "1") {
                isAI = true;
                break;
            }
            else if (ans == "no" || ans == "n" || ans == "0") {
                isAI = false;
                break;
            }
            if (ans == "q" || ans == "Q") {
                return false;
            }
            cout << "Invalid answer. Please type 'yes' or 'no' " << endl;
        }
    }
    return true;
}




int main(int argc, char** argv) {
    cout << "MauMau with code by Tech-Mouse. For Sofia" << endl;

    // to be called if --help was used
    if (argc == 2 && strcmp(argv[1], "--help") == 0) {
        cout << "Usage: Mau-Mau [number of players] [AI|no]" << endl;
        cout << "Example: Mau-Mau.exe 5 no" << endl;
        cout << "Example 2: Mau-Mau.exe 6 AI" << endl;
        return 0;
    }

    size_t numOfPlayers = 0;
    bool isAI = false;

    if (!setupGame(argc, argv, numOfPlayers, isAI)) {
        cout << "Quitting..." << endl;
        return 0;
    }

    // prepare and run the game
    Game game = Game();

    game.prepare(numOfPlayers, isAI);
    game.play();
}