#pragma once
#include "MenuCommand.h"
#include "NewGameCommand.h"

class LoadGameCommand : public MenuCommand {
public:
    bool execute(Game& game, Position*& position, bool& gameLoaded) const override;
};