#pragma once
#include "GameEndCommand.h"


bool GameEndCommand::execute(Game& game, Position* position, bool& gameEnd) const
{
    if (isConditionMet(game, position))
    {
        handleCondition(position);
        gameEnd = true;
        return true; // Condition met, game should end
    }
    return false; // Condition not met
}