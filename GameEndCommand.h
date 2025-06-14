// GameEndCommand.h
#pragma once
#include "Command.h"

class GameEndCommand : public Command {
protected:
    virtual bool isConditionMet(Game& game, Position* position) const = 0;
    virtual void handleCondition(Position* position) const = 0;
public:
    bool execute(Game& game, Position* position, bool& gameEnd) const override;
};