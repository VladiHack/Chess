#include "Piece.h"
#include "Board.h"

Board::Board()
{
  
    
    setInitialPosition();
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

void Board::setInitialPosition()
{
    for (int row = 0; row < ROWS; ++row)
    {
        for (int col = 0; col < COLS; ++col) {
            squares[row][col] = nullptr;  // Explicitly set to null
        }
    }
    // Place white pieces
    squares[0][0] = new Rook(PieceColor::White);
    squares[0][1] = new Knight(PieceColor::White);
    squares[0][2] = new Bishop(PieceColor::White);
    squares[0][3] = new Queen(PieceColor::White);
    squares[0][4] = new King(PieceColor::White);
    squares[0][5] = new Bishop(PieceColor::White);
    squares[0][6] = new Knight(PieceColor::White);
    squares[0][7] = new Rook(PieceColor::White);

    for (int col = 0; col < COLS; ++col)
    {
        squares[1][col] = new Pawn(PieceColor::White);
    }

    // Place black pieces
    squares[7][0] = new Rook(PieceColor::Black);
    squares[7][1] = new Knight(PieceColor::Black);
    squares[7][2] = new Bishop(PieceColor::Black);
    squares[7][3] = new Queen(PieceColor::Black);
    squares[7][4] = new King(PieceColor::Black);
    squares[7][5] = new Bishop(PieceColor::Black);
    squares[7][6] = new Knight(PieceColor::Black);
    squares[7][7] = new Rook(PieceColor::Black);

    for (int col = 0; col < COLS; ++col)
    {
        squares[6][col] = new Pawn(PieceColor::Black);
    }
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
    //Convert coordinates
    row--; col--;


    //check if squares[row][col] already has a piece
    

    squares[row][col] = piece;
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