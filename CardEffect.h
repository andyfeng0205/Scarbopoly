#ifndef CARDEFFECT_H
#define CARDEFFECT_H

class Player;
class Game;

class CardEffect {
public:
    virtual ~CardEffect() = default;
    virtual void apply(Player &player, Game &game) = 0;
};

// Receive money from the bank
class GainMoney : public CardEffect {
    int amount;

public:
    GainMoney(int amount);
    void apply(Player &player, Game &game) override;
};

// Pay money to the bank
class PayMoney : public CardEffect {
    int amount;

public:
    PayMoney(int amount);
    void apply(Player &player, Game &game) override;
};

// Move forward or backward
class MovePlayer : public CardEffect {
    int steps;

public:
    MovePlayer(int steps);
    void apply(Player &player, Game &game) override;
};

// Send the player to Tims Line
class SendToTims : public CardEffect {
public:
    void apply(Player &player, Game &game) override;
};

// Send the player to Collect OSAP
class MoveToOSAP : public CardEffect {
public:
    void apply(Player &player, Game &game) override;
};

// Receive a Roll Up the Rim Cup
class GainCup : public CardEffect {
public:
    void apply(Player &player, Game &game) override;
};

#endif