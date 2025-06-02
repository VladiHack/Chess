#include "Pawn.h"

Pawn::Pawn(PieceColor color)
    : Piece(color, PieceType::Pawn, (color == PieceColor::White) ? L'♙' : L'♟') {}


bool Pawn::isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const
{
    if (isOutOfBoard(ROWS, COLS, toRow, toCol))
    {
        return false;
    }


    int direction = (color == PieceColor::White) ? 1 : -1;
    int startRow = (color == PieceColor::White) ? 1 : 6;

    // Basic forward move
    if (fromCol == toCol)
    {
        // Single step forward
        if (toRow - fromRow == direction && board.getPieceAt(toRow + 1, toCol + 1) == nullptr)
        {
            return true;
        }

        // Double step from starting position
        if ((fromRow == startRow) && (toRow - fromRow == direction+direction))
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
        Piece* target = board.getPieceAt(toRow + 1, toCol + 1);
        if (target != nullptr && target->getColor() != color)
        {
            return true;
        }
    }

    // TODO: Add en passant etc.

    return false;
}
