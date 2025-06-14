#pragma once
#include "Command.h"
#include "Position.h"

class PromotionCommand : public Command
{
private:
    int toRow;
    int toCol;
    Piece* piece;

public:
    PromotionCommand(int toRow, int toCol, Piece* piece);
    bool execute(Game& game, Position* position, bool& gameEnd) const override;
};