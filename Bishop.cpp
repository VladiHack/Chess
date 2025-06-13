#include "Bishop.h"

Bishop::Bishop(PieceColor color)
    : Piece(color, PieceType::Bishop, (color == PieceColor::White) ? Constants::WhiteBishopIcon : Constants::BlackBishopIcon){}

bool Bishop::isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const
{
    // Check bounds
    if (isOutOfBoard(Constants::ROWS, Constants::COLS, toRow, toCol) || remainsOnTheSameSquare(fromRow, fromCol, toRow, toCol))
    {
        return false;
    }

    int rowDiff = toRow - fromRow;
    int colDiff = toCol - fromCol;

    // Check move is diagonal: absolute row and col differences must be equal and non-zero
    if (absVal(rowDiff) != absVal(colDiff) || rowDiff == 0)
    {
        return false;
    }

    int stepRow = (rowDiff > 0) ? Constants::DirectionWhitePiece : Constants::DirectionBlackPiece;
    int stepCol = (colDiff > 0) ? Constants::DirectionWhitePiece : Constants::DirectionBlackPiece;

    // Check path is clear (exclude destination square)
    int currRow = fromRow + stepRow;
    int currCol = fromCol + stepCol;
    while (currRow != toRow && currCol != toCol)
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

Bishop* Bishop::clone() const 
{
    return new Bishop(*this);
}