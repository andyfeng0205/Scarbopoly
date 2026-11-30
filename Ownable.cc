#include "Ownable.h"
#include "Game.h"
#include <iostream>
using namespace std;

Ownable::Ownable(string name, int position, int purchasePrice) 
    : Square{name, position}, owner{nullptr}, purchasePrice{purchasePrice}, mortgaged{false} {}

void Ownable::landOn(Player &player, Game &game) {
    if (owner == nullptr) {
        cout << player.getName() << ", " << getName() << " is for sale for $"
             << purchasePrice << ". Would you like to buy it? (yes/no): ";
        string answer;
        while (cin >> answer && answer != "yes" && answer != "no") {
            cout << "Please type yes or no: ";
        }
        if (answer == "yes") {
            if (game.getBank()->purchaseProperty(player, *this)) {
                cout << player.getName() << " bought " << getName() << "." << endl;
                return;
            }
            cout << "You cannot afford " << getName() << "." << endl;
        }
        game.auction(*this);
    } else if (owner != &player && !mortgaged) {
        chargeRentOrTuition(player, game);
    }
}

void Ownable::mortgage() {
    mortgaged = true;
}

void Ownable::unmortgage() {
    mortgaged = false;
}

void Ownable::setOwner(Player *player) {
    owner = player;
}

void Ownable::setMortgaged(bool status){
    mortgaged = status;
}

Player *Ownable::getOwner() const {
    return owner;
}

int Ownable::getPurchasePrice() const {
    return purchasePrice;
}

bool Ownable::isMortgaged() const {
    return mortgaged;
}