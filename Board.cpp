#include "Piece.h"
#include "Board.h"

Board::Board()
{
    for (int row = 0; row <Constants::ROWS; ++row)
    {
        for (int col = 0; col <Constants::COLS; ++col)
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

    if (row<0 || row>=Constants::ROWS || col<0 || col >=Constants::COLS)
    {
        //throw exception
        throw std::out_of_range("Invalid coordinates!");
    }

    return squares[row][col];
}

void Board::setPieceAt(int row, int col, Piece * piece)
{
    delete squares[row][col];
    squares[row][col] = piece;
}

void Board::play(int rowFrom,int ColFrom,int rowTo, int colTo, Piece* piece)
{
    if (isOutOfBoard(Constants::ROWS,Constants::COLS, rowTo, colTo))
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
    for (int i = 0; i <Constants::ROWS; i++)
    {
        for (int j = 0; j <Constants::COLS; j++)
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
    for (int i = 0; i <Constants::ROWS; i++)
    {
        for (int j = 0; j <Constants::COLS; j++)
        {
            if (board.squares[i][j])
            {
                squares[i][j] = board.squares[i][j]->clone();
            }
            else
            {
                squares[i][j] = nullptr;
            }
        }
    }
}

void Board::free()
{
    for (int i = 0; i <Constants::ROWS; i++)
    {
        for (int j = 0; j <Constants::COLS; j++)
        {
            delete squares[i][j];
            squares[i][j] = nullptr;
        }
    }
}