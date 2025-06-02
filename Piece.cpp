#include "Board.h"
#include "Piece.h"

Piece::Piece()
    : color(PieceColor::White), type(PieceType::Empty), symbol(U' ') {}

Piece::Piece(PieceColor color, PieceType type,const wchar_t symbol)
    : color(color), type(type), symbol(symbol) {}

Piece::Piece(const Piece& piece):
    color(piece.color), type(piece.type), symbol(piece.symbol) {}

PieceColor Piece::getColor() const 
{
    return color;
}

PieceType Piece::getType() const
{
    return type;
}

wchar_t Piece::getSymbol() const
{
    return symbol;
}


