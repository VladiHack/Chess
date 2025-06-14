#pragma once
#include "GameEndCommand.h"

class StalemateCommand : public GameEndCommand 
{
protected:
    bool isConditionMet(Game& game, Position* position) const override;
    void handleCondition(Position* position) const override;
};