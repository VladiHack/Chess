#pragma once
#include "NewGameCommand.h"

bool NewGameCommand::execute(Game& game, Position*& position, bool& gameLoaded) const
{
        position = new Position();
        position->setStartingPosition();
        game = Game();
        game.addPosition(new Position(*position));
        gameLoaded = true;
        return true;
}
