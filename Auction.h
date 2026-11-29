#ifndef AUCTION_H
#define AUCTION_H

#include "Ownable.h"

class Game;

class Auction{
public:
    Auction() = default;

    void auction(Ownable &property, Game &game);
};

#endif