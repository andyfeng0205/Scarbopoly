#ifndef GAME_H
#define GAME_H

#include "Subject.h"
#include "Player.h"
#include "Bank.h"
#include "Auction.h"
#include "Dice.h"
#include "Ownable.h"
#include <string>
#include <vector>

using namespace std;

class Board;
class TextDisplay;

#define MAX_PLAYERS 8

class Game : public Subject {
    vector<Player *> players;
    Board *board;
    int currentPlayer;
    bool gameOver;
    bool canRoll;
    Auction *auctionManager;
    Bank *bank;
    Dice *dice;
    TextDisplay *display;
    Player *debtor;
    Player *creditor;
    int debtAmount;

public:
    Game();
    ~Game();

    // Game flow
    void startGame();
    void rollDice(int d1 = -1, int d2 = -1);
    void nextTurn();

    // Commands
    void trade(string client, string give, string receive);
    void improveBuilding(string campusBuilding, string buyOrSell);
    void mortgage(string property);
    void unmortgage(string property);
    void handleBankruptcy();

    // Display commands
    void assets() const;
    void all() const;

    // Save and load
    void save(string filename);
    void load(string filename);

    // Gameplay coordination
    void handlePayment(Player &from, Player *to, int amount);
    void auction(Ownable &property);

    // Getters
    Dice *getDice() const;
    const Board *getBoard() const;
    const vector<Player *> &getPlayers() const;
    Bank *getBank();
    bool isGameOver() const;
    
    void movePlayer(int steps);

private:
    void endGame();
    void assets(const Player &player) const;
    Player *getCurrentPlayer() const;
    Player *findPlayer(string name) const;
};

#endif