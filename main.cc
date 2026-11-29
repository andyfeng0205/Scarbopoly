#include <iostream>
#include <string>
#include <fstream>
#include "Game.h"
#include "CommandInterpreter.h"

using namespace std;

int main(int argc, char *argv[]){
    Game game;
    string file;
    bool testing = false;

    for(int i = 1; i < argc; ++i){ // ./scarbopoly -load filename -testing
        string arg = argv[i];
        if(arg == "-load"){
            if(i+1 >= argc){
                cerr << "Missing file." << endl;
                return 1;
            }
            file = argv[++i];
        }else if(arg == "-testing"){
            testing = true;
        }else{
            cerr << "Invalid command-line argument." << endl;
            return 1; 
        }
    }

    CommandInterpreter cmd(&game, testing);

    if(file.empty()){
        game.startGame();
    }else{
        game.load(file);
    }

    while(!game.isGameOver() && cmd.readCommand()){
        cmd.parseCommand();
        cmd.executeCommand();
    }

    return 0;
}