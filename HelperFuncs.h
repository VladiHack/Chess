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

// Check for L shape move: (2,1) or (1,2)
inline bool isLShapeMove(int rowDiff, int colDiff)
{
    if ((rowDiff == 2 && colDiff == 1) || (rowDiff == 1 && colDiff == 2))
    {
        return true;
    }
    return false;
}

