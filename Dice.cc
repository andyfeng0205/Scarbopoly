#include "Dice.h"
#include <cstdlib>

Dice::Dice() : dice1{0}, dice2{0} {}

void Dice::roll() {
    dice1 = rand() % 6 + 1; // generate a number between 1 and 6
    dice2 = rand() % 6 + 1;
}

void Dice::roll(int d1, int d2){
    dice1 = d1;
    dice2 = d2;
}

int Dice::getDice1() const {
    return dice1;
}

int Dice::getDice2() const {
    return dice2;
}

int Dice::getSum() const{
    return dice1 + dice2;
}