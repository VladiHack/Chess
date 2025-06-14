#pragma once
#include "MyString.h"
#include "Game.h"
class Command 
{
public:
    virtual bool execute(Game& game, Position* position, bool& gameEnd) const = 0;
    virtual ~Command() {}
};
