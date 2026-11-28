#include "Special.h"
#include "CardEffect.h"
#include "Player.h"
#include "Game.h"
#include "Bank.h"
#include "Ownable.h"
#include "CampusBuilding.h"

#include <iostream>
#include <cstdlib>

using namespace std;

// Special

Special::Special(const string &name, int position)
    : Square{name, position} {}

// Helper function for Roll Up the Rim cups

static bool tryGainCup(Player &player, Game &game) {
    int totalCups = 0;

    for (Player *p : game.getPlayers()) {
        totalCups += p->getNumCups();
    }

    if (totalCups < 4 && rand() % 100 == 0) {
        GainCup effect;
        effect.apply(player, game);
        return true;
    }

    return false;
}

// Collect OSAP

CollectOSAP::CollectOSAP(const string &name, int position)
    : Special{name, position} {}

void CollectOSAP::landOn(Player &player, Game &game) {
    GainMoney effect{200};
    effect.apply(player, game);
}

// Tims Line

TimsLine::TimsLine(const string &name, int position)
    : Special{name, position} {}

void TimsLine::landOn(Player &player, Game &game) {
    cout << player.getName()
         << " is visiting Tims Line." << endl;
}

// Go To Tims

GoToTims::GoToTims(const string &name, int position)
    : Special{name, position} {}

void GoToTims::landOn(Player &player, Game &game) {
    SendToTims effect;
    effect.apply(player, game);
}

// Raccoon Raid

RaccoonRaid::RaccoonRaid(const string &name, int position)
    : Special{name, position} {}

void RaccoonRaid::landOn(Player &player, Game &game) {
    cout << player.getName()
         << "'s backpack was raided by raccoons!"
         << endl;
}

// Goose Nesting

GooseNesting::GooseNesting(const string &name, int position)
    : Special{name, position} {}

void GooseNesting::landOn(Player &player, Game &game) {
    // No gameplay effect.
}

// Co-op Fee

CoopFee::CoopFee(const string &name, int position)
    : Special{name, position} {}

void CoopFee::landOn(Player &player, Game &game) {
    PayMoney effect{150};
    effect.apply(player, game);
}

// Tuition

Tuition::Tuition(const string &name, int position)
    : Special{name, position} {}

void Tuition::landOn(Player &player, Game &game) {
    int totalWorth = player.getMoney();

    for (Ownable *property : player.getProperties()) {
        totalWorth += property->getPurchasePrice();

        CampusBuilding *building =
            dynamic_cast<CampusBuilding *>(property);

        if (building != nullptr) {
            totalWorth += building->getImprovementLevel()
                        * building->getImprovementPrice();
        }
    }

    int percentageFee = totalWorth / 10;

    cout << "Choose how to pay tuition:" << endl;
    cout << "1. Pay $300" << endl;
    cout << "2. Pay 10% of total worth ($"
         << percentageFee << ")" << endl;

    string choice;

    while (cin >> choice) {
        if (choice == "1") {
            PayMoney effect{300};
            effect.apply(player, game);
            return;
        } else if (choice == "2") {
            PayMoney effect{percentageFee};
            effect.apply(player, game);
            return;
        } else {
            cout << "Invalid choice. Enter 1 or 2."
                 << endl;
        }
    }
}

// SL (Student Centre)

SL::SL(const string &name, int position)
    : Special{name, position} {}

void SL::landOn(Player &player, Game &game) {
    if (tryGainCup(player, game)) {
        return;
    }

    int random = rand() % 24;

    CardEffect *effect = nullptr;

    if (random < 3) {
        effect = new MovePlayer{-3};
    } else if (random < 7) {
        effect = new MovePlayer{-2};
    } else if (random < 11) {
        effect = new MovePlayer{-1};
    } else if (random < 14) {
        effect = new MovePlayer{1};
    } else if (random < 18) {
        effect = new MovePlayer{2};
    } else if (random < 22) {
        effect = new MovePlayer{3};
    } else if (random == 22) {
        effect = new SendToTims{};
    } else {
        effect = new MoveToOSAP{};
    }

    effect->apply(player, game);

    delete effect;
}

// AA (Arts and Administration Building)

AA::AA(const string &name, int position)
    : Special{name, position} {}

void AA::landOn(Player &player, Game &game) {
    if (tryGainCup(player, game)) {
        return;
    }

    int random = rand() % 18;

    CardEffect *effect = nullptr;

    if (random < 1) {
        effect = new PayMoney{200};
    } else if (random < 3) {
        effect = new PayMoney{100};
    } else if (random < 6) {
        effect = new PayMoney{50};
    } else if (random < 12) {
        effect = new GainMoney{25};
    } else if (random < 15) {
        effect = new GainMoney{50};
    } else if (random < 17) {
        effect = new GainMoney{100};
    } else {
        effect = new GainMoney{200};
    }

    effect->apply(player, game);

    delete effect;
}