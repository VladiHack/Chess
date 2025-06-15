#pragma once

#include "Board.h"
#include "Constants.h"

class Position {
private:
    Board board;             
    PieceColor sideToPlayColor;      

public:
    Position();
    Position(const Position& other);
    Position& operator=(const Position& other);
    ~Position() = default;

    void setStartingPosition();

    const Board& getBoard() const;
    Board& getBoard();

    bool isWhiteToPlay() const;
    PieceColor getSideToPlay() const;
    void changeSideToPlay();
    void setSideToPlayColor(PieceColor color);

    bool squareIsAttacked(int row, int col, PieceColor byColor) const;
    bool canShortCastle(PieceColor color) const;
    bool canLongCastle(PieceColor color) const;
    
    bool hasLegalMoves(PieceColor color) const;
    bool isInCheck(PieceColor color) const;
    bool isLegalMove(int rowFrom, int coLFrom, int rowTo, int colTo) const;

    bool isCheckMate(PieceColor color) const;
    bool isStalemate(PieceColor color) const;


    void promotePawnIfNeeded(int row, int col, PieceType promoteTo);
    bool isInsufficientMaterial() const;

    // Squares between rook and king:(must be empty)
    bool hasEmptyInBetweenSquares(int row, int colStart,int colFinish, PieceColor color) const;


    bool operator==(const Position& other) const;
    bool operator!=(const Position& other) const;
};
