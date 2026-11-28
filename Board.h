#ifndef BOARD_H
#define BOARD_H

#include <vector>
#include <memory>
#include <string>

class Square;
class Block;

using namespace std;

class Board {
    unique_ptr<Square> squares[40];
    vector<unique_ptr<Block>> blocks;
public: 
    Board();
    ~Board();

    Square *findSquare(const string &name) const;
    Square *getSquare(int position) const;
};

#endif
