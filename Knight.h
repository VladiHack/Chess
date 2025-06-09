#pragma once
#include "Piece.h"
#include "Board.h"
#include "HelperFuncs.h"

class Knight : public Piece
{
public:
    Knight(PieceColor color);

    // Override to implement Knight-specific move logic
    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const override;
    Knight* clone() const override;
};
