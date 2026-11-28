#ifndef BOARD_H
#define BOARD_H

using namespace std;

class Board {
    Square *board[40];
public: 
    Board();
    ~Board();

    Square *findSquare(string name);
    Square *getSquare(int position);
};

#endif
