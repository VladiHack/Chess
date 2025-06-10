#include "Knight.h"

Knight::Knight(PieceColor color)
    : Piece(color, PieceType::Knight, (color == PieceColor::White) ? L'♘' : L'♞')
{}

bool Knight::isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const
{
    if (isOutOfBoard(Constants::ROWS, Constants::COLS, toRow, toCol) || remainsOnTheSameSquare(fromRow, fromCol, toRow, toCol))
    {
        return false;
    }

    int rowDiff = absVal(toRow - fromRow);
    int colDiff = absVal(toCol - fromCol);

    // Check for L shape move: (2,1) or (1,2)
    if (!((rowDiff == 2 && colDiff == 1) || (rowDiff == 1 && colDiff == 2)))
        return false;

    // Check destination square
    Piece* target = board.getPieceAt(toRow, toCol);
    if (target == nullptr)
    {
        // empty square
        return true;
    }

    // If occupied, can only move if target is enemy piece
    return target->getColor() != color;
}

Knight* Knight::clone() const
{
    return new Knight(*this);
}