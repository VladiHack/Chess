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
        piece->setHasMoved(rowFrom,ColFrom,rowTo,colTo);
    }
    

    if (piece&&piece->getType() == PieceType::Pawn)
    {
        if (isEnPassantMove(rowFrom, ColFrom, rowTo, colTo, piece))
        {
            //Clear square of the pawn next to ours
            squares[rowFrom][colTo] = nullptr;
        }
    }

    squares[rowTo][colTo] = piece;
    squares[rowFrom][ColFrom] = nullptr;
}


bool Board::isEnPassantMove(int rowFrom, int colFrom, int rowTo, int colTo, Piece* piece) const
{
    if (!piece || piece->getType() != PieceType::Pawn)
        return false;

    int direction = (piece->getColor() == PieceColor::White) ? 1 : -1;

    // En passant: pawn moves diagonally by one square to an empty square
    if (abs(colTo - colFrom) == 1 && (rowTo - rowFrom) == direction && squares[rowTo][colTo] == nullptr)
    {
         Piece* adjacentPawn = squares[rowFrom][colTo];
        if (adjacentPawn && adjacentPawn->getType() == PieceType::Pawn &&
            adjacentPawn->getColor() != piece->getColor() &&
             adjacentPawn->getHasMoved())
        {
            return true;
        }
    }

    return false;
}

void Board::getKingCoordinates(int& row, int& col, PieceColor color)
{
    for (int i = 0; i < Constants::ROWS; i++)
    {
        for (int j = 0; j < Constants::COLS; j++)
        {
            if (squares[i][j] && squares[i][j]->getColor()==color && squares[i][j]->getType() == PieceType::King)
            {
                row = i;
                col = j;
                return;
            }
        }
    }
}


bool Board::operator==(const Board& other) const 
{
    for (int i = 0; i < Constants::ROWS; ++i)
    {
        for (int j = 0; j < Constants::COLS; ++j)
        {
            Piece* thisPiece = squares[i][j];
            Piece* otherPiece = other.squares[i][j];

            if (thisPiece == nullptr && otherPiece == nullptr)
            {
                continue;
            }
            if (thisPiece == nullptr || otherPiece == nullptr)
            {
                return false;
            }

            if (thisPiece->getType() != otherPiece->getType() || thisPiece->getColor() != otherPiece->getColor() )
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