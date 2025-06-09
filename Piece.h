#pragma once
#include "Constants.h"
enum class PieceColor { White, Black };
enum class PieceType { Pawn, Rook, Knight, Bishop, Queen, King, Empty };

class Board;

class Piece 
{
protected:
    PieceColor color;
    PieceType type;
    wchar_t symbol;
    bool hasMoved;

public:
    Piece();
    Piece(PieceColor color, PieceType type,const wchar_t symbol, bool hasMoved);
    Piece(PieceColor color, PieceType type, const wchar_t symbol);
    Piece(const Piece& piece);
    virtual ~Piece() = default;

    PieceColor getColor() const;
    PieceType getType() const;
    wchar_t getSymbol() const;
    bool getHasMoved() const;
    void setHasMoved();

    virtual bool isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const = 0;
    virtual Piece* clone() const = 0;
};