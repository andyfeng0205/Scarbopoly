#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

#include "Game.h"
#include "CommandInterpreter.h"
#include "TextDisplay.h"

using namespace std;

int main(int argc, char *argv[]) {
    string filename;
    bool testing = false;

    // Process command-line arguments
    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];

        if (arg == "-load") {
            if (i + 1 >= argc || argv[i + 1][0] == '-') {
                cerr << "Error: Missing filename after -load." << endl;
                return 1;
            }

            filename = argv[++i];

        } else if (arg == "-testing") {
            testing = true;

        } else {
            cerr << "Error: Invalid argument: " << arg << endl;
            return 1;
        }
    }

    // Initialize the random number generator
    srand(time(nullptr));

    // Initialize the game
    Game game;

    // Initialize the command interpreter
    CommandInterpreter cmd(&game, testing);

    // Initialize and attach the text display
    TextDisplay display(game);
    game.attach(&display);

    // Start a new game or load a saved game
    if (filename.empty()) {
        game.startGame();
    } else {
        game.load(filename);
    }

    // Main game loop
    while (!game.isGameOver() && cmd.readCommand()) {
        cmd.parseCommand();
        cmd.executeCommand();
    }

    // Detach the observer
    game.detach(&display);

    return 0;
}