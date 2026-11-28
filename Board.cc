#include "Board.h"
#include "Square.h"
#include "Block.h"
#include "Observer.h"

using namespace std;

Board::Board(){
    //TODO: Initialize the 40 squares
    //TODO: Initialize the blocks
    //TODO: Connect the blocks to buildings
}

Board::~Board(){}

Square *Board::findSquare(const string &name) const{
    for(int i = 0; i < 40; ++i){
        if(squares[i] != nullptr){
            if(squares[i]->getName() == name){
                return squares[i].get();
            }
        }
    }
    return nullptr;
}

Square *Board::getSquare(int position) const{
    if(position < 0 || position >= 40){
        return nullptr;
    }
    return squares[position].get();
}

void Board::attach(Observer *observer){
    if(observer == nullptr){
        return;
    }
    for(Observer *o : observers){
        if(o == observer){
            return;
        }
    }
    observers.push_back(observer);
}

void Board::detach(Observer *observer){
    for(auto it = observers.begin(); it != observers.end(); ++it){
        if(*it == observer){
            observers.erase(it);
            return;
        }
    }
}

void Board::notifyObservers(){
    for(Observer *observer : observers){
        observer->notify();
    }
}