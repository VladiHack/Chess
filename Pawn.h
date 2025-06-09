#pragma once
#include "Piece.h"
#include "Board.h"  
#include "HelperFuncs.h"

class Pawn : public Piece
{
public:
    Pawn(PieceColor color);


    // Override to implement pawn-specific move logic
    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const override;
    Pawn* clone() const override;
};
