#include "King.h"
#include <cmath>
#include "Board.h"

King::King(PieceColor color) : Piece(color, PieceType::King, (color == PieceColor::White) ? Constants::WhiteKingIcon : Constants::BlackKingIcon) {}

bool King::isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const 
{
    // Check bounds
    if (isOutOfBoard(Constants::ROWS,Constants::COLS, toRow, toCol) || remainsOnTheSameSquare(fromRow,fromCol,toRow,toCol))
    {
        return false;
    }

    // Can't capture own piece
    Piece* target = board.getPieceAt(toRow, toCol); 
    if (target && target->getColor() == this->color)
    {
        return false;
    }

    int rowDiff = std::abs(toRow - fromRow);
    int colDiff = std::abs(toCol - fromCol);

    // King moves one square in any direction
    return (rowDiff <= 1 && colDiff <= 1 && rowDiff+colDiff>0);
}

King* King::clone() const 
{
    return new King(*this);
}