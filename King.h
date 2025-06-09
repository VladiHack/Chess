#pragma once
#include "Piece.h"
#include "Board.h"

class King : public Piece {
public:
    King(PieceColor color);

    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const override;
    King* clone() const override;
};
