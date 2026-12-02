#include "CommandInterpreter.h"
#include "Game.h"
#include <iostream>
#include <sstream>
#include <string>
using namespace std;

CommandInterpreter::CommandInterpreter(Game *game, bool testing)
    : game{game}, testing{testing} {}

CommandInterpreter::~CommandInterpreter() = default;

bool CommandInterpreter::readCommand() {
    while (getline(cin, command)) {
        if (command.find_first_not_of(" \t\r") != string::npos) {
            return true;
        }
    }
    return false;
}

void CommandInterpreter::parseCommand() {
    istringstream iss{command};

    // Clear previous command information
    commandType = "";
    give = "";
    receive = "";
    property = "";
    player2 = "";
    buyOrSell = "";
    filename = "";
    d1 = -1;
    d2 = -1;
    validCommand = false;

    // Read command type
    if(!(iss >> commandType)) return;

    string extra;
    if(commandType == "roll") {
        if((iss >> ws).eof()) {
            validCommand = true;
        }
        else if(testing) {
            if(iss >> d1 >> d2) {
                if(d1 >= 0 && d2 >= 0) {
                    if(!(iss >> extra)) validCommand = true;
                }
            }
        }
    }
    else if(commandType == "next" ||
            commandType == "bankrupt" ||
            commandType == "assets" ||
            commandType == "all") {

        if(!(iss >> extra)) validCommand = true;
    }
    else if(commandType == "trade") {
        if(iss >> player2 >> give >> receive) {
            if(!(iss >> extra)) validCommand = true;
        }
    }
    else if(commandType == "improve") {
        if(iss >> property >> buyOrSell) {
            if(buyOrSell == "buy" || buyOrSell == "sell") {
                if(!(iss >> extra)) validCommand = true;
            }
        }
    }
    else if(commandType == "mortgage" || commandType == "unmortgage") {
        if(iss >> property) {
            if(!(iss >> extra)) validCommand = true;
        }
    }
    else if(commandType == "save") {
        if(iss >> filename) {
            if(!(iss >> extra)) validCommand = true;
        }
    }
}
 
void CommandInterpreter::executeCommand() const {
    if(!validCommand) {
        cout << "Invalid command." << endl;
        return;
    }

    if(commandType == "roll") game->rollDice(d1, d2);
    else if(commandType == "next") game->nextTurn();
    else if(commandType == "trade") game->trade(player2, give, receive);
    else if(commandType == "improve") game->improveBuilding(property, buyOrSell);
    else if(commandType == "mortgage") game->mortgage(property);
    else if(commandType == "unmortgage") game->unmortgage(property);
    else if(commandType == "bankrupt") game->handleBankruptcy();
    else if(commandType == "assets") game->assets();
    else if(commandType == "all") game->all();
    else if(commandType == "save") game->save(filename);
}