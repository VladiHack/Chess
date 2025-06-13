#pragma once
#include "Piece.h"
#include "Board.h"  
#include "HelperFuncs.h"

class Pawn : public Piece
{
private:
    bool hasJustDoubleMoved = false;
public:
    Pawn(PieceColor color);


    // Override to implement pawn-specific move logic
    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const override;
    Pawn* clone() const override;


    void setHasMoved(int rowFrom,int colFrom,int rowTo,int colTo) override;
    bool getHasMoved() const override;
    virtual void setHasMoved(bool val) override;

};
