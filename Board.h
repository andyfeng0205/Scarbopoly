#ifndef BOARD_H
#define BOARD_H

#include <vector>
#include <memory>
#include <string>

class Square;

using namespace std;

class Board {
    unique_ptr<Square> squares[40];
public: 
    Board();
    ~Board();

    Square *findSquare(const string &name) const;
    Square *getSquare(int position) const;
};

#endif
