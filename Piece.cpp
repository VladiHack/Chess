#include "Board.h"
#include "Piece.h"

Piece::Piece()
    : color(PieceColor::White), type(PieceType::Empty), symbol(U' '), hasMoved(false) {}

Piece::Piece(PieceColor color, PieceType type,const wchar_t symbol, bool hasMoved)
    : color(color), type(type), symbol(symbol),hasMoved(hasMoved) {}
Piece::Piece(PieceColor color, PieceType type, const wchar_t symbol)
    : color(color), type(type), symbol(symbol),hasMoved(false){}
Piece::Piece(const Piece& piece):
    color(piece.color), type(piece.type), symbol(piece.symbol),hasMoved(piece.hasMoved) {}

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

bool Piece::getHasMoved() const
{
    return hasMoved;
}

void Piece::setHasMoved(int rowFrom,int colFrom,int rowTo,int colTo)
{
    hasMoved = true;
}
void Piece::setHasMoved(bool val)
{
    hasMoved = val;
}

bool Piece::operator==(const Piece& other) const 
{
    return this->type == other.type &&
        this->color == other.color &&
        this->symbol == other.symbol;
}

bool Piece::operator!=(const Piece& other) const
{
    return !(*this == other);
}