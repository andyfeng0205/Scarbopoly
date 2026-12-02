#include "Game.h"
#include "Player.h"
#include "Board.h"
#include "Square.h"
#include "Bank.h"
#include "Auction.h"
#include "Dice.h"
#include "Ownable.h"
#include "TextDisplay.h"
#include "CampusBuilding.h"

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <fstream>

using namespace std;

// Constructor
Game::Game()
    : players{},
      board{new Board{}},
      currentPlayer{0},
      gameOver{false},
      canRoll{true},
      auctionManager{new Auction{}},
      bank{new Bank{}},
      dice{new Dice{}},
      display{nullptr},
      debtor{nullptr},
      creditor{nullptr},
      debtAmount{0} {}

// Destructor
Game::~Game() {
    for (Player *player : players) {
        delete player;
    }

    delete board;
    delete auctionManager;
    delete bank;
    delete dice;
    delete display;
}

// Start the game
void Game::startGame() {
    gameOver = false;
    currentPlayer = 0;
    canRoll = true;

    cout << "Welcome to Scarbopoly!" << endl;

    int numPlayers;

    // Ask for number of players
    cout << "Enter the number of players: ";
    cin >> numPlayers;

    while(numPlayers < 2 || numPlayers > MAX_PLAYERS){
        cout << "Invalid number of players. Enter again: ";
        cin >> numPlayers;
    }
    
    // initialize players
    for(int i = 0; i < numPlayers; ++i){
        string name;
        char piece;

        cout << "Enter player " << i + 1 << "'s name: ";
        cin >> name;

        cout << "Enter player's game piece: ";
        cin >> piece;

        players.push_back(new Player(name, piece, 1500, 0, false, 0, 0, false, 0, {}));
    }

    // Attach and notify TextDisplay
    display = new TextDisplay{*this};
    attach(display);
    notifyObservers();
}

// End the game
void Game::endGame() {
    gameOver = true;

    cout << "Game Over!" << endl;

    for (Player *player : players) {
        if (!player->isBankrupt()) {
            cout << player->getName() << " wins!" << endl;
            break;
        }
    }
}

// Roll dice
void Game::rollDice(int d1, int d2) {
    if (gameOver || players.empty()) {
        return;
    }

    Player *player = getCurrentPlayer();

    if (!canRoll) {
        cout << "You cannot roll again this turn." << endl;
        return;
    }

    if (debtor != nullptr) {
        cout << debtor->getName() << " must pay $" << debtAmount
             << " or declare bankruptcy before rolling." << endl;
        return;
    }

    if (d1 >= 0 && d2 >= 0) {
        dice->roll(d1, d2);
    } else {
        dice->roll();
    }

    int dice1 = dice->getDice1();
    int dice2 = dice->getDice2();
    int total = dice1 + dice2;

    cout << "Dice 1: " << dice1 << endl;
    cout << "Dice 2: " << dice2 << endl;
    cout << "Total: " << total << endl;

    if (player->isInTims()) {
        canRoll = false;

        if (dice1 == dice2) {
            cout << "You rolled doubles and left the Tims Line!" << endl;
            player->setInTims(false);
            player->setCurrentTimsTurn(0);
            movePlayer(total);
            return;
        }

        if (player->getCurrentTimsTurn() < 2) {
            player->setCurrentTimsTurn(player->getCurrentTimsTurn() + 1);
            cout << "No doubles. You stay in the Tims Line." << endl;
            notifyObservers();
            return;
        }

        cout << "Third turn in the Tims Line. You must leave." << endl;

        bool usedCup = false;
        if (player->getNumCups() > 0) {
            cout << "Use a Roll Up the Rim cup? (yes/no): ";
            string answer;
            while (cin >> answer && answer != "yes" && answer != "no") {
                cout << "Please type yes or no: ";
            }
            if (answer == "yes") {
                player->removeCup();
                usedCup = true;
                cout << "You used a Roll Up the Rim cup." << endl;
            }
        }

        if (!usedCup) {
            handlePayment(*player, nullptr, 50);
        }

        player->setInTims(false);
        player->setCurrentTimsTurn(0);

        if (debtor != nullptr) {
            notifyObservers();
            return;
        }

        movePlayer(total);
        return;
    }

    if (dice1 == dice2) {
        player->incrementDoubles();

        if (player->getConsecutiveDoubles() == 3) {
            cout << "Three doubles in a row! Go to the Tims Line." << endl;
            player->setPosition(10);
            player->setInTims(true);
            player->setCurrentTimsTurn(0);
            player->resetDoubles();
            canRoll = false;
            notifyObservers();
            return;
        }

        cout << "You rolled doubles! Roll again." << endl;
        canRoll = true;
    } else {
        canRoll = false;
    }

    movePlayer(total);

    if (player->isInTims()) {
        canRoll = false;
    }
}

// Move the current player
void Game::movePlayer(int steps) {
    if (players.empty() || board == nullptr) {
        return;
    }

    Player *player = getCurrentPlayer();

    int oldPosition = player->getPosition();

    player->move(steps);

    int newPosition = player->getPosition();

    // Collect OSAP when passing or landing on square 0.
    if (steps > 0) {
        int timesPassed = (oldPosition + steps) / 40;

        if (timesPassed > 0) {
            bank->payPlayer(*player, 200 * timesPassed);
        }
    }

    cout << player->getName()
         << " moved to square "
         << newPosition << endl;

    // Collect OSAP must not be awarded again in landOn().
    Square *square = board->getSquare(newPosition);
    if (square != nullptr) {
        square->landOn(*player, *this);
    }

    notifyObservers();
}

// Next turn
void Game::nextTurn() {
    if (gameOver || players.empty()) {
        return;
    }

    if (debtor != nullptr) {
        if (debtor->getMoney() >= debtAmount) {
            Player *from = debtor;
            Player *to = creditor;
            int amount = debtAmount;
            debtor = nullptr;
            creditor = nullptr;
            debtAmount = 0;
            handlePayment(*from, to, amount);
        } else {
            cout << debtor->getName() << " still owes $" << debtAmount
                 << ". Raise money or declare bankruptcy." << endl;
            return;
        }
    }

    if (canRoll) {
        cout << "You must roll before ending your turn." << endl;
        return;
    }

    int activePlayers = 0;

    for (Player *player : players) {
        if (!player->isBankrupt()) {
            activePlayers++;
        }
    }

    if (activePlayers <= 1) {
        endGame();
        return;
    }

    getCurrentPlayer()->resetDoubles();

    // Skip bankrupt players.
    do {
        currentPlayer = (currentPlayer + 1) % players.size();
    } while (players[currentPlayer]->isBankrupt());

    canRoll = true;

    cout << "Current player: "
         << getCurrentPlayer()->getName() << endl;

    notifyObservers();
}

// Trade
void Game::trade(string client, string give, string receive) {
    Player *other = findPlayer(client);
    Player *current = getCurrentPlayer();

    if (current == nullptr || other == nullptr) {
        cout << "Player not found." << endl;
        return;
    }

    if (current == other) {
        cout << "You cannot trade with yourself." << endl;
        return;
    }

    if (other->isBankrupt()) {
        cout << "You cannot trade with a bankrupt player." << endl;
        return;
    }

    int giveMoney = 0;
    int receiveMoney = 0;
    char extra;

    istringstream giveStream{give};
    bool giveIsMoney = (giveStream >> giveMoney) && !(giveStream >> extra);

    istringstream receiveStream{receive};
    bool receiveIsMoney = (receiveStream >> receiveMoney) && !(receiveStream >> extra);

    if (giveIsMoney && receiveIsMoney) {
        cout << "You cannot trade money for money." << endl;
        return;
    }

    Ownable *giveProperty = nullptr;
    Ownable *receiveProperty = nullptr;

    if (giveIsMoney) {
        if (giveMoney <= 0 || giveMoney > current->getMoney()) {
            cout << "You cannot offer $" << give << "." << endl;
            return;
        }
    } else {
        giveProperty = dynamic_cast<Ownable *>(board->findSquare(give));
        if (giveProperty == nullptr || giveProperty->getOwner() != current) {
            cout << "You do not own " << give << "." << endl;
            return;
        }
    }

    if (receiveIsMoney) {
        if (receiveMoney <= 0 || receiveMoney > other->getMoney()) {
            cout << client << " cannot pay $" << receive << "." << endl;
            return;
        }
    } else {
        receiveProperty = dynamic_cast<Ownable *>(board->findSquare(receive));
        if (receiveProperty == nullptr || receiveProperty->getOwner() != other) {
            cout << client << " does not own " << receive << "." << endl;
            return;
        }
    }

    for (Ownable *property : {giveProperty, receiveProperty}) {
        CampusBuilding *traded = dynamic_cast<CampusBuilding *>(property);
        if (traded == nullptr) {
            continue;
        }
        for (int i = 0; i < 40; ++i) {
            CampusBuilding *building = dynamic_cast<CampusBuilding *>(board->getSquare(i));
            if (building != nullptr
                && building->getMonopolyBlock() == traded->getMonopolyBlock()
                && building->getImprovementLevel() > 0) {
                cout << "Trade rejected: " << traded->getName()
                     << "'s monopoly has improvements." << endl;
                return;
            }
        }
    }

    cout << client << ", " << current->getName() << " offers " << give
         << " for " << receive << ". Type accept or reject: ";

    string answer;
    while (cin >> answer && answer != "accept" && answer != "reject") {
        cout << "Please type accept or reject: ";
    }

    if (answer != "accept") {
        cout << "Trade rejected." << endl;
        return;
    }

    if (giveIsMoney) {
        bank->transferMoney(*current, *other, giveMoney);
    } else {
        current->removeProperty(giveProperty);
        other->addProperty(giveProperty);
        giveProperty->setOwner(other);
    }

    if (receiveIsMoney) {
        bank->transferMoney(*other, *current, receiveMoney);
    } else {
        other->removeProperty(receiveProperty);
        current->addProperty(receiveProperty);
        receiveProperty->setOwner(current);
    }

    cout << "Trade completed." << endl;
    notifyObservers();
}

// Improve building
void Game::improveBuilding(string campusBuilding,
                           string buyOrSell) {
    if (buyOrSell != "buy" && buyOrSell != "sell") {
        cout << "Invalid improvement command." << endl;
        return;
    }

    Square *square = board->findSquare(campusBuilding);
    if(square == nullptr){
        cout << "Building does not exist." << endl;
        return;
    }

    CampusBuilding *building = dynamic_cast<CampusBuilding*>(square);

    if(building == nullptr){
        cout << "This property cannot be improved." << endl;
        return;
    }

    if(building->getOwner() != getCurrentPlayer()){
        cout << "You do not own this building." << endl;
        return;
    }

    if(buyOrSell == "buy"){
        if(bank->purchaseImprovement(*getCurrentPlayer(), *building)){
            notifyObservers();
        }
    }else{
        if(bank->sellImprovement(*getCurrentPlayer(), *building)){
            notifyObservers();
        }
    }
}

// Mortgage
void Game::mortgage(string property) {
    Square *square = board->findSquare(property);
    if(square == nullptr){
        cout << "This property does not exist." << endl;
        return;
    }
    Ownable *ownable = dynamic_cast<Ownable*>(square);
    if(ownable == nullptr){
        cout << "This property cannot be mortgaged." << endl;
        return;
    }
    if(ownable->getOwner() != getCurrentPlayer()){
        cout << "You do not own this property." << endl;
        return;
    }
    // Call mortgage and notify observers
    if(bank->mortgage(*getCurrentPlayer(), *ownable)){
        notifyObservers();
    }
}

// Unmortgage
void Game::unmortgage(string property) {
    Square *square = board->findSquare(property);
    if(square == nullptr){
        cout << "This property does not exist." << endl;
        return;
    }
    Ownable *ownable = dynamic_cast<Ownable*>(square);
    if(ownable == nullptr){
        cout << "This property cannot be unmortgaged." << endl;
        return;
    }
    if(ownable->getOwner() != getCurrentPlayer()){
        cout << "You do not own this property." << endl;
        return;
    }
    // Call unmortgage and notify observers
    if(bank->unmortgage(*getCurrentPlayer(), *ownable)){
        notifyObservers();
    }
}

// Handle mandatory payments
void Game::handlePayment(Player &from, Player *to, int amount) {
    if (amount <= 0) {
        return;
    }

    bool success;

    if (to == nullptr) {
        success = bank->collectMoney(from, amount);
    } else {
        success = bank->transferMoney(from, *to, amount);
    }

    if (!success) {
        debtor = &from;
        creditor = to;
        debtAmount = amount;

        cout << from.getName() << " owes $" << amount << " but only has $"
             << from.getMoney() << "." << endl;
        cout << "Mortgage properties, sell improvements, or trade to raise money, "
             << "then type next. Or type bankrupt to drop out." << endl;

        return;
    }

    cout << from.getName() << " paid $" << amount << endl;
}

// Bankruptcy
void Game::handleBankruptcy() {
    if (debtor == nullptr || debtor != getCurrentPlayer()) {
        cout << "You can only declare bankruptcy when you owe more than you have." << endl;
        return;
    }

    Player *bankruptPlayer = debtor;
    Player *receiver = creditor;
    debtor = nullptr;
    creditor = nullptr;
    debtAmount = 0;

    vector<Ownable *> owned = bankruptPlayer->getProperties();
    for (Ownable *property : owned) {
        bankruptPlayer->removeProperty(property);
    }

    int money = bankruptPlayer->getMoney();
    bankruptPlayer->pay(money);

    if (receiver != nullptr) {
        receiver->recieve(money);

        for (Ownable *property : owned) {
            property->setOwner(receiver);
            receiver->addProperty(property);
        }

        while (bankruptPlayer->getNumCups() > 0) {
            bankruptPlayer->removeCup();
            receiver->addCup();
        }
    } else {
        while (bankruptPlayer->getNumCups() > 0) {
            bankruptPlayer->removeCup();
        }
    }

    bankruptPlayer->setBankrupt(true);
    cout << bankruptPlayer->getName() << " has dropped out of university!" << endl;

    if (receiver == nullptr) {
        for (Ownable *property : owned) {
            property->setOwner(nullptr);
            property->setMortgaged(false);
            CampusBuilding *building = dynamic_cast<CampusBuilding *>(property);
            if (building != nullptr) {
                while (building->getImprovementLevel() > 0) {
                    building->sellImprovement();
                }
            }
            auction(*property);
        }
    }

    canRoll = false;
    notifyObservers();
    nextTurn();
}

// Current player's assets
void Game::assets() const {
    Player *player = getCurrentPlayer();

    if (player != nullptr) {
        assets(*player);
    }
}

// Specified player's assets
void Game::assets(const Player &player) const {
    cout << player.getName() << endl;
    cout << player.getAssets() << endl;
}

// All players' assets
void Game::all() const {
    for (const Player *player : players) {
        if (!player->isBankrupt()) {
            assets(*player);
        }
    }
}

// Save game
void Game::save(string filename) {
    ofstream file(filename);

    if(!file.is_open()){
        cout << "Unable to open file." << endl;
        return;
    }

    // Count active players
    int numPlayers = 0;
    for(Player *player : players){
        if(!player->isBankrupt()){
            ++numPlayers;
        }
    }
    
    file << numPlayers << endl;

    // Save active players in turn order

    for(size_t i = 0; i < players.size(); ++i){
        int index = (currentPlayer + i) % players.size();
        Player *player = players[index];

        if(player->isBankrupt()){
            continue;
        }

        file << player->getName() << " "
             << player->getPiece() << " "
             << player->getNumCups() << " "
             << player->getMoney() << " "
             << player->getPosition();

        //Tracking Tims Line
        if(player->getPosition() == 10){
            if(player->isInTims()){
                file << " 1 " << player->getCurrentTimsTurn();
            }else{
                file << " 0";
            }
        }
        file << endl;
    }

    // Save properties in board order
    for(int i = 0; i < 40; ++i){
        Ownable *property = dynamic_cast<Ownable*>(board->getSquare(i));
        if(property == nullptr){
            continue;
        }
        file << property->getName() << " ";
        
        if(property->getOwner() == nullptr){
            file << "BANK";
        }else{
            file << property->getOwner()->getName();
        }
        if(property->isMortgaged()){
            file << " -1";
        }else{
            file << " " << property->getImprovementLevel();
        }
        file << endl;
    }

    file.close();
    cout << "Game saved successfully." << endl;

}

// Load game
void Game::load(string filename) {
    ifstream file(filename);

    if(!file.is_open()){
        cout << "Unable to open file." << endl;
        return;
    }

    gameOver = false;
    currentPlayer = 0;
    canRoll = true;

    // Read number of players
    int numPlayers;

    if(!(file >> numPlayers) || numPlayers < 2 || numPlayers > MAX_PLAYERS){
        cout << "Invalid number of players." << endl;
        return;
    }

    // Initialize players
    for(int i = 0; i < numPlayers; ++i){
        string name;
        char piece;
        int numCups;
        int money;
        int position;
        bool inTims = false;
        int currentTimsTurn = 0;
        
        if(!(file >> name >> piece >> numCups >> money >> position)){
            cout << "Invalid player information." << endl;
            return;
        }
        if(position < 0 || position >= 40 || position == 30){
            cout << "Invalid player position." << endl;
            return;
        }

        // Load Tims Line information
        if(position == 10){
            if(!(file >> inTims)){
                cout << "Invalid Tims status." << endl;
                return;
            }

            if(inTims){
                if(!(file >> currentTimsTurn) || currentTimsTurn < 0 || currentTimsTurn > 2){
                    cout << "Invalid number of Tims turns." << endl;
                    return;
                }
            }
        }
        // Create Player using saved information
        players.push_back(new Player(name, piece, money, position, inTims, currentTimsTurn,
                                     numCups, false, 0, {}));
    }
    // Load Ownable Properties in board order
    for(int i = 0; i < 40; ++i){
        Square *square = board->getSquare(i);
        Ownable *property = dynamic_cast<Ownable*>(square);

        if(property == nullptr){
            continue;
        }
        string propertyName;
        string ownerName;
        int improvements;
        if(!(file >> propertyName >> ownerName >> improvements)){
            cout << "Invalid property information." << endl;
            return;
        }
        if(propertyName != property->getName()){
            cout << "Invalid property order." << endl;
            return;
        }
        if(improvements < -1 || improvements > 5){
            cout << "Invalid improvement level." << endl;
            return;
        }
        if(ownerName != "BANK"){
            Player *owner = findPlayer(ownerName);
            if(owner == nullptr){
                cout << "Invalid property owner." << endl;
                return;
            }
            property->setOwner(owner);
            owner->addProperty(property);
        }
        if(improvements == -1){
            property->setMortgaged(true);
        }else{
            CampusBuilding *building = dynamic_cast<CampusBuilding*>(property);
            
            if(building != nullptr){
                for(int j = 0; j < improvements; ++j){
                    building->improve();
                }
            }else if(improvements != 0){
                cout << "Invalid property improvements." << endl;
                return;
            }
        }
    }
    file.close();

    // attach and notify textdisplay
    display = new TextDisplay{*this};
    attach(display);
    notifyObservers();

    cout << "Game loaded successfully." << endl;
}

// Auction a property
void Game::auction(Ownable &property) {
    auctionManager->auction(property, *this);
}

// Get Dice
Dice *Game::getDice() const {
    return dice;
}

// Get Board
const Board *Game::getBoard() const {
    return board;
}

// Get Bank
Bank *Game::getBank() {
    return bank;
}

// Get all players
const vector<Player *> &Game::getPlayers() const {
    return players;
}

// Get current player
Player *Game::getCurrentPlayer() const {
    if (players.empty()) {
        return nullptr;
    }

    return players[currentPlayer];
}

// Check whether the game has ended
bool Game::isGameOver() const {
    return gameOver;
}

// Find a player by name
Player *Game::findPlayer(string name) const {
    for (Player *player : players) {
        if (player->getName() == name) {
            return player;
        }
    }

    return nullptr;
}