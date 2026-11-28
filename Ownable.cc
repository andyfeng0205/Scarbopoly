#include "Ownable.h"
#include "Game.h"
using namespace std;

Ownable::Ownable(string name, int position, int purchasePrice) 
    : Square{name, position}, owner{nullptr}, purchasePrice{purchasePrice}, mortgaged{false} {}

void Ownable::landOn(Player &player, Game &game) {
    if (owner == nullptr) {
        // TO-DO: Property is unowned, offer to sell to the player
    } else if (owner != &player && !mortgaged) {
        // Property is owned by another player and not mortgaged, charge rent or tuition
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