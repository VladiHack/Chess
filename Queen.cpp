#include "Queen.h"
#include "Rook.h"
#include "Bishop.h"

Queen::Queen(PieceColor color)
    : Piece(color, PieceType::Queen, (color == PieceColor::White) ? Constants::WhiteQueenIcon : Constants::BlackQueenIcon)
{}

bool Queen::isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const
{
    Rook rookLogic(color);
    Bishop bishopLogic(color);

    return rookLogic.isValidMove(fromRow, fromCol, toRow, toCol, board) ||
        bishopLogic.isValidMove(fromRow, fromCol, toRow, toCol, board);
}

Queen* Queen::clone() const
{
    return new Queen(*this);
}
