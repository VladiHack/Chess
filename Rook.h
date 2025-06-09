#pragma once
#include "Piece.h"
#include "Board.h"
#include "HelperFuncs.h"

class Rook : public Piece
{
public:
    Rook(PieceColor color);

    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const override;
    Rook* clone() const override;
};
