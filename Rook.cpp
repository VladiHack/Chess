#include "Rook.h"

Rook::Rook(PieceColor color)
    : Piece(color, PieceType::Rook, (color == PieceColor::White) ? L'♖' : L'♜') {}

bool Rook::isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const
{
    if (isOutOfBoard(Constants::ROWS, Constants::COLS, toRow, toCol) || remainsOnTheSameSquare(fromRow, fromCol, toRow, toCol))
    {
        return false;
    }

    // Check move is horizontal or vertical
    if (fromRow != toRow && fromCol != toCol)
    {
        return false;
    }

    int stepRow = 0;
    int stepCol = 0;

    if (fromRow == toRow) 
    {
        // horizontal move
        stepCol = (toCol > fromCol) ? 1 : -1;
    }
    else
    {
        // vertical move
        stepRow = (toRow > fromRow) ? 1 : -1;
    }

    // Check path is clear (exclude destination square)
    int currRow = fromRow + stepRow;
    int currCol = fromCol + stepCol;
    while (currRow != toRow || currCol != toCol)
    {
        if (board.getPieceAt(currRow, currCol) != nullptr)
        {
            // path blocked
            return false; 
        }
        currRow += stepRow;
        currCol += stepCol;
    }

    // Check destination square
    Piece* target = board.getPieceAt(toRow, toCol);
    if (target == nullptr)
    {
        // empty square
        return true;
    }

    return target->getColor() != color; // capture enemy piece
}

Rook* Rook::clone() const 
{
    return new Rook(*this);
}