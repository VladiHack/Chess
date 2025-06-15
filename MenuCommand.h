#pragma once
#include "Game.h"
#include "Position.h"

class MenuCommand 
{
public:
    virtual bool execute(Game& game, Position*& position, bool& gameLoaded) const = 0;
    virtual ~MenuCommand() = default;
};