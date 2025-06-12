#pragma once
#include "MyVector.hpp"
#include "Position.h"

class Game {
private:
    MyVector<Position*> history;

public:
    Game();
    ~Game();

    void addPosition(Position* position);
    bool isThreefoldRepetition() const;

    const MyVector<Position*>& getHistory() const;
};
