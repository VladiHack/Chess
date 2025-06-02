#pragma once

namespace Constants {

    constexpr int BoardSize = 8;

    // King starting positions
    constexpr int WhiteKingRow = 0;
    constexpr int BlackKingRow = 7;
    constexpr int KingCol = 4;

    // Rook starting positions
    constexpr int KingsideRookCol = 7;
    constexpr int QueensideRookCol = 0;

    // Castling path columns (for king move + check)
    constexpr int KingsideCastleCols[3] = { 4, 5, 6 }; // current, through, target
    constexpr int QueensideCastleCols[3] = { 4, 3, 2 }; // current, through, target

    // Empty squares between king and rook
    constexpr int WhiteKingsideEmptyCols[2] = { 5, 6 };
    constexpr int WhiteQueensideEmptyCols[3] = { 1, 2, 3 };

    constexpr int BlackKingsideEmptyCols[2] = { 5, 6 };
    constexpr int BlackQueensideEmptyCols[3] = { 1, 2, 3 };

}
