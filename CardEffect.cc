#include "CardEffect.h"
#include "Player.h"
#include "Game.h"
#include "Bank.h"
#include <iostream>

using namespace std;

// GainMoney

GainMoney::GainMoney(int amount) : amount{amount} {}

void GainMoney::apply(Player &player, Game &game) {
    game.getBank()->payPlayer(player, amount);

    cout << player.getName() << " received $"
         << amount << "." << endl;
}

// PayMoney

PayMoney::PayMoney(int amount) : amount{amount} {}

void PayMoney::apply(Player &player, Game &game) {
    cout << player.getName() << " must pay $"
         << amount << "." << endl;

    game.handlePayment(player, nullptr, amount);
}

// MovePlayer

MovePlayer::MovePlayer(int steps) : steps{steps} {}

void MovePlayer::apply(Player &player, Game &game) {
    game.movePlayer(steps);
}

// SendToTims

void SendToTims::apply(Player &player, Game &game) {
    player.setPosition(10);
    player.setInTims(true);
    player.setCurrentTimsTurn(0);
    player.resetDoubles();

    cout << player.getName()
         << " was sent to Tims Line." << endl;
}

// MoveToOSAP

void MoveToOSAP::apply(Player &player, Game &game) {
    int steps = (40 - player.getPosition()) % 40;

    game.movePlayer(steps);
}

// GainCup

void GainCup::apply(Player &player, Game &game) {
    int totalCups = 0;

    for (Player *p : game.getPlayers()) {
        totalCups += p->getNumCups();
    }

    if (totalCups < 4) {
        player.addCup();

        cout << player.getName()
             << " received a Roll Up the Rim Cup."
             << endl;
    }
}