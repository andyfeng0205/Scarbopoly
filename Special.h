#ifndef SPECIAL_H
#define SPECIAL_H

#include "Square.h"
#include <string>
using namespace std;

class Player;
class Game;

class Special : public Square {
public:
    Special(const string &name, int position);
    virtual ~Special() = default;

    virtual void landOn(Player &player, Game &game) override = 0;
};

class CollectOSAP : public Special {
public:
    CollectOSAP(const string &name, int position);
    void landOn(Player &player, Game &game) override;
};

class SL : public Special {
public:
    SL(const string &name, int position);
    void landOn(Player &player, Game &game) override;
};

class NeedlesHall : public Special {
public:
    NeedlesHall(const string &name, int position);
    void landOn(Player &player, Game &game) override;
};

class Tuition : public Special {
public:
    Tuition(const string &name, int position);
    void landOn(Player &player, Game &game) override;
};

class TimsLine : public Special {
public:
    TimsLine(const string &name, int position);
    void landOn(Player &player, Game &game) override;
};

class GoToTims : public Special {
public:
    GoToTims(const string &name, int position);
    void landOn(Player &player, Game &game) override;
};

class GooseNesting : public Special {
public:
    GooseNesting(const string &name, int position);
    void landOn(Player &player, Game &game) override;
};

class CoopFee : public Special {
public:
    CoopFee(const string &name, int position);
    void landOn(Player &player, Game &game) override;
};

class RaccoonRaid : public Special {
public:
    RaccoonRaid(const string &name, int position);
    void landOn(Player &player, Game &game) override;
};

class AA : public Special {
public:
    AA(const string &name, int position);
    void landOn(Player &player, Game &game) override;
};

#endif