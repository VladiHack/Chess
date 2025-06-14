#pragma once
#include "MenuCommand.h"

class NewGameCommand : public MenuCommand 
{
public:
    bool execute(Game& game, Position*& position, bool& gameLoaded) const override;
};