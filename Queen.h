#pragma once
#include "Piece.h"
#include "Board.h"

class Queen : public Piece
{
public:
    Queen(PieceColor color);

    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const override;
    Queen* clone() const override;

};
