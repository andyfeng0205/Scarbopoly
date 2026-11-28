#ifndef BOARD_H
#define BOARD_H

#include <vector>
#include <memory>
#include <string>

class Square;
class Block;
class Observer;

using namespace std;

class Board {
    unique_ptr<Square> squares[40];
    vector<unique_ptr<Block>> blocks;
    vector<Observer*> observers;
public: 
    Board();
    ~Board();

    Square *findSquare(const string &name) const;
    Square *getSquare(int position) const;
    void attach(Observer* observer);
    void detach(Observer* observer);
    void notifyObservers();
};

#endif
