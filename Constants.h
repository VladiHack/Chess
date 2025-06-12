#pragma once

namespace Constants {

    static constexpr const char* FILE_NAME = "game.dat";

    constexpr int BoardSize = 8;

    constexpr int ROWS = 8;
    constexpr int COLS = 8;

    // King starting positions
    constexpr int WhiteKingRow = 0;
    constexpr int BlackKingRow = 7;
    constexpr int KingCol = 4;

    // Rook starting positions
    constexpr int KingsideRookCol = 7;
    constexpr int QueensideRookCol = 0;

    // Queen starting positions
    constexpr int WhiteQueenRow = 0;
    constexpr int BlackQueenRow = 7;
    constexpr int QueenCol = 3;

    // Knight starting positions
    constexpr int KingsideKnightCol = 6;
    constexpr int QueensideKnightCol = 1;

    // Bishop starting positions
    constexpr int KingsideBishopCol = 5;
    constexpr int QueensideBishopCol = 2;

    // Pawn starting rows
    constexpr int WhitePawnRow = 1;
    constexpr int BlackPawnRow = 6;

    // Full rows for major pieces
    constexpr int WhiteBackRank = 0;
    constexpr int BlackBackRank = 7;

}

