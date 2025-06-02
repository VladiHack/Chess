#pragma once

inline int absVal(int a) 
{
    return (a >= 0) ? a : -a;
}

inline bool isOutOfBoard(int ROWS, int COLS, int row, int col) {
    return row < 0 || row >= ROWS || col < 0 || col >= COLS;
}
