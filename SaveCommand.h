#pragma once
#include "Command.h"

class SaveCommand : public Command
{
public:
    bool execute(Game& game, Position* position, bool& gameEnd) const override;
};