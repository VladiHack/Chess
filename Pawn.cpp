#include "Pawn.h"

Pawn::Pawn(PieceColor color)
    : Piece(color, PieceType::Pawn, (color == PieceColor::White) ? L'♙' : L'♟') {}


bool Pawn::isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const
{
    if (isOutOfBoard(Constants::ROWS,Constants::COLS, toRow, toCol))
    {
        return false;
    }


    int direction = (color == PieceColor::White) ? 1 : -1;
    int startRow = (color == PieceColor::White) ? 1 : 6;

    // Basic forward move
    if (fromCol == toCol)
    {
        // Single step forward
        if (toRow - fromRow == direction && board.getPieceAt(toRow + direction, toCol) == nullptr)
        {
            return true;
        }

        // Double step from starting position
        if ((fromRow == startRow) && (toRow - fromRow == 2*direction))
        {
            //Check if there are other pieces on the way
            if (board.getPieceAt(fromRow + direction, fromCol) == nullptr && board.getPieceAt(toRow, toCol) == nullptr)
            {
                return true;
            }

        }
    }

    // Capture diagonally
    if (absVal(toCol - fromCol) == 1 && toRow - fromRow == direction)
    {
        Piece* target = board.getPieceAt(toRow, toCol);
        if (target != nullptr && target->getColor() != color)
        {
            return true;
        }
    }

    // TODO: Add en passant etc.

    return false;
}
Pawn* Pawn::clone() const 
{
    return new Pawn(*this);
}