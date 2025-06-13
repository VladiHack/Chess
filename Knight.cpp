#include "Knight.h"

Knight::Knight(PieceColor color)
    : Piece(color, PieceType::Knight, (color == PieceColor::White) ? Constants::WhiteKnightIcon : Constants::BlackKnightIcon)
{}

bool Knight::isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const
{
    if (isOutOfBoard(Constants::ROWS, Constants::COLS, toRow, toCol) || remainsOnTheSameSquare(fromRow, fromCol, toRow, toCol))
    {
        return false;
    }

    int rowDiff = absVal(toRow - fromRow);
    int colDiff = absVal(toCol - fromCol);

    if (!isLShapeMove(rowDiff, colDiff))
    {
        return false;
    }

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