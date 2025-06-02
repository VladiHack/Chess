#pragma once

#include "Board.h"
#include "Constants.h"

class Position {
private:
    Board board;             
    PieceColor sideToPlayColor;
    int moveNumber;           

    int timeWhiteSeconds;    
    int timeBlackSeconds;     
    int incrementSeconds;    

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

    /*
    void incrementMoveNumber();
    int getWhiteTime() const;
    int getBlackTime() const;
    void setWhiteTime(int seconds);
    void setBlackTime(int seconds);

    int getIncrement() const;
    void setIncrement(int seconds);
    */
    bool operator==(const Position& other) const;
    bool operator!=(const Position& other) const;
};
