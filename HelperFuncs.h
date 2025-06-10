#pragma once

inline int absVal(int a) 
{
    return (a >= 0) ? a : -a;
}

inline bool isOutOfBoard(int ROWS, int COLS, int row, int col) {
    return row < 0 || row >= ROWS || col < 0 || col >= COLS;
}

inline const char* colorToStr(PieceColor color)
{
    if (color == PieceColor::White)
    {
        return "White";
    }

    return "Black";
}
inline bool isDoubleJumpMove(int rowFrom, int colFrom, int rowTo, int colTo)
{
    return (absVal(rowTo - rowFrom) == 2 && (colTo == colFrom));
}

inline bool remainsOnTheSameSquare(int rowFrom, int colFrom, int rowTo, int colTo)
{
    return (rowFrom == rowTo) && (colFrom == colTo);
}

