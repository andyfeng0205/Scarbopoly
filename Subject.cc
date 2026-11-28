#include "Subject.h"

using namespace std;

void Subject::attach(Observer *observer){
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

void Subject::detach(Observer *observer){
    for(auto it = observers.begin(); it != observers.end(); ++it){
        if(*it == observer){
            observers.erase(it);
            return;
        }
    }
}

void Subject::notifyObservers() const{
    for(Observer *observer : observers){
        observer->notify();
    }
}