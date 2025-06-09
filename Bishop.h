#pragma once
#include "Piece.h"
#include "Board.h"
#include "HelperFuncs.h"

class Bishop : public Piece
{
public:
    Bishop(PieceColor color);

    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const override;
    Bishop* clone() const override;
};
