#pragma once
#include "MyVector.hpp"
#include "Position.h"
#include <fstream>

class Game 
{
private:
    MyVector<Position*> history;

public:
    Game();
    ~Game();

    void addPosition(Position* position);
    bool isThreefoldRepetition() const;

    const MyVector<Position*>& getHistory() const;


    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
};
