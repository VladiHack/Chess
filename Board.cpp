#include "Piece.h"
#include "Board.h"

Board::Board()
{
    for (int row = 0; row < ROWS; ++row)
    {
        for (int col = 0; col < COLS; ++col)
        {
            squares[row][col] = nullptr;
        }
    }
}

Board::Board(const Board& other)
{
    copyFrom(other);
}
Board& Board::operator=(const Board& other)
{
    if (this != &other)
    {
        free();
        copyFrom(other);
    }
    return *this;
}

Board::~Board()
{
    free();
}

Piece* Board::getPieceAt(int row, int col) const
{
    //Convert coordinates

    if (row<0 || row>=ROWS || col<0 || col >= COLS)
    {
        //throw exception
        throw std::out_of_range("Invalid coordinates!");
    }

    return squares[row][col];
}

void Board::setPieceAt(int row, int col, Piece * piece)
{
    //check if squares[row][col] already has a piece
    
    squares[row][col] = piece;
}

void Board::play(int rowFrom,int ColFrom,int rowTo, int colTo, Piece* piece)
{
    if (isOutOfBoard(ROWS, COLS, rowTo, colTo))
    {
        return;
    }

    if (piece)
    {
        piece->setHasMoved();
    }
    squares[rowTo][colTo] = piece;
    squares[rowFrom][ColFrom] = nullptr;
}

 
bool Board::operator==(const Board& other) const
{
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (squares[i][j] != other.squares[i][j])
            {
                return false;
            }
        }
    }
    return true;
}
bool Board::operator!=(const Board& other) const
{
    return !(*this == other);
}

void Board::copyFrom(const Board& board)
{
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            squares[i][j] = board.squares[i][j];
        }
    }
}
void Board::free()
{
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            delete squares[i][j];
            squares[i][j] = nullptr;
        }
    }
}