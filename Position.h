#pragma once
#include "Board.h"

    class Position {
    private:
        Board board;
        int moveNumber;
        bool whiteToPlay;

    public:
        Position();
        Position(const Position& other);
        Position& operator=(const Position& other);
        ~Position();

        void setStartingPosition();

        int getMoveNumber() const;
        void setMoveNumber(int moveNumber);

        bool isWhiteToPlay() const;
        void changeSideToPlay();

        const Board& getBoard() const;
        Board& getBoard();

        bool operator==(const Position& other) const;
        bool operator!=(const Position& other) const;
    };
