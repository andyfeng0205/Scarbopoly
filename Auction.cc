#include "Auction.h"
#include "Game.h"
#include "Player.h"
#include "Ownable.h"
#include "Bank.h"
#include <iostream>
#include <string>
#include <sstream>
#include <vector>

using namespace std;

// runs an auction for a property
void Auction::auction(Ownable &property, Game &game) {
    vector<Player *> bidders;
    for (Player *player : game.getPlayers()) {
        if (!player->isBankrupt()) {
            bidders.push_back(player);
        }
    }

    int highestBid = 0;
    Player *highestBidder = nullptr;

    size_t i = 0;
    while (bidders.size() > 1) {
        Player *bidder = bidders[i];
        bool withdraws = false;
        while (true) {
            cout << bidder->getName() << ", current bid is $" << highestBid
                 << ". Enter a higher bid or \"withdraw\": ";

            string input;
            if (!(cin >> input)) {
                withdraws = true;
                break;
            }

            if (input == "withdraw") {
                withdraws = true;
                break;
            }

            istringstream ss{input};
            int amount;
            char extra;
            if (ss >> amount && !(ss >> extra)) {
                if (amount <= highestBid) {
                    cout << "Bid must be more than $" << highestBid << "." << endl;
                } else if (amount > bidder->getMoney()) {
                    cout << "You only have $" << bidder->getMoney() << "." << endl;
                } else {
                    highestBid = amount;
                    highestBidder = bidder;
                    break;
                }
            } else {
                cout << "Enter a bid amount or \"withdraw\"." << endl;
            }
        }
        if (withdraws) {
            bidders.erase(bidders.begin() + i);
            if (i >= bidders.size()) {
                i = 0;
            }
        } else {
            i = (i + 1) % bidders.size();
        }
    }

    if (highestBidder != nullptr) {
        game.getBank()->collectMoney(*highestBidder, highestBid);
        highestBidder->addProperty(&property);
        property.setOwner(highestBidder);
        cout << highestBidder->getName() << " won " << property.getName()
             << " for $" << highestBid << "." << endl;
    } else {
        cout << "No bids. " << property.getName() << " stays with the bank." << endl;
    }
}