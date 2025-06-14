#pragma once
#include "Command.h"

class ExitCommand : public Command
{
public:
    bool execute(Game& game, Position* position, bool& gameEnd) const override;
};