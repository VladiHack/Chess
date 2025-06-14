#pragma once
#include "Command.h"
#include "Position.h"
#include "Board.h"
#include "Piece.h"

class MoveCommand : public Command
{
private:
    int fromRow;
    int fromCol;
    int toRow;
    int toCol;
    Piece* piece;
    Board& board;

public:
    MoveCommand(int fromRow, int fromCol, int toRow, int toCol, Piece* piece, Board& board);
    bool execute(Game& game, Position* position, bool& gameEnd) const override;
};