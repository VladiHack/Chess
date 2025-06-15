#pragma once
#include <stdexcept>
#include "Board.h"
#include "Pawn.h"
#include "Rook.h"
#include "Knight.h"
#include "Bishop.h"
#include "Queen.h"
#include "King.h"
#include "Constants.h"



class Piece;

class Board
{
private:
    Piece* squares[Constants::ROWS][Constants::COLS]; // Each square contains a piece or nullptr

public:
    Board();
    Board(const Board& other);
    Board& operator=(const Board& other);
    ~Board();

    Piece* getPieceAt(int row, int col) const;
    void setPieceAt(int row, int col, Piece* piece);

    void play(int rowFrom, int ColFrom, int rowTo, int colTo, Piece* piece);
    bool isEnPassantMove(int rowFrom, int colFrom, int rowTo, int colTo, Piece* piece) const;

    void getKingCoordinates(int& row, int& col, PieceColor color) const;

    bool operator==(const Board& other) const;
    bool operator!=(const Board& other) const;

    void copyFrom(const Board& board);
    void free();
};
