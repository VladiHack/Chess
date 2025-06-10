#pragma once

#include "Board.h"
#include "Constants.h"

class Position {
private:
    Board board;             
    PieceColor sideToPlayColor;
    int moveNumber;           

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

    int getMoveNumber() const;
    void setMoveNumber(int number);

    bool squareIsAttacked(int row, int col, PieceColor byColor);
    bool canShortCastle(PieceColor color);
    bool canLongCastle(PieceColor color);
    
    bool hasLegalMoves(PieceColor color) const;
    bool isInCheck(PieceColor color);
    bool isLegalMove(int rowFrom, int coLFrom, int rowTo, int colTo);

    bool isCheckMate(PieceColor color);
    bool isStalemate(PieceColor color);

    bool operator==(const Position& other) const;
    bool operator!=(const Position& other) const;
};
