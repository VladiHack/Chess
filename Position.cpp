#include "Position.h"


Position::Position(): board(), sideToPlayColor(PieceColor::White), moveNumber(1),
timeWhiteSeconds(600), timeBlackSeconds(600), incrementSeconds(5) // default: 10 min + 5s
{
    setStartingPosition();
}


Position::Position(const Position& other)
    : board(other.board), moveNumber(other.moveNumber), sideToPlayColor(PieceColor::White),
    timeWhiteSeconds(other.timeWhiteSeconds),timeBlackSeconds(other.timeBlackSeconds),incrementSeconds(other.incrementSeconds){}

Position& Position::operator=(const Position& other) 
{
    if (this != &other)
    {
        board = other.board;
        moveNumber = other.moveNumber;
        sideToPlayColor = other.sideToPlayColor;
    }
    return *this;
}

void Position::setStartingPosition() 
{
    board.free();  

    // White pieces
    board.setPieceAt(0, 0, new Rook(PieceColor::White));
    board.setPieceAt(0, 1, new Knight(PieceColor::White));
    board.setPieceAt(0, 2, new Bishop(PieceColor::White));
    board.setPieceAt(0, 3, new Queen(PieceColor::White));
    board.setPieceAt(0, 4, new King(PieceColor::White));
    board.setPieceAt(0, 5, new Bishop(PieceColor::White));
    board.setPieceAt(0, 6, new Knight(PieceColor::White));
    board.setPieceAt(0, 7, new Rook(PieceColor::White));

    for (int col = 0; col < 8; ++col) 
    {
        board.setPieceAt(1, col, new Pawn(PieceColor::White));
    }

    // Black pieces
    board.setPieceAt(7, 0, new Rook(PieceColor::Black));
    board.setPieceAt(7, 1, new Knight(PieceColor::Black));
    board.setPieceAt(7, 2, new Bishop(PieceColor::Black));
    board.setPieceAt(7, 3, new Queen(PieceColor::Black));
    board.setPieceAt(7, 4, new King(PieceColor::Black));
    board.setPieceAt(7, 5, new Bishop(PieceColor::Black));
    board.setPieceAt(7, 6, new Knight(PieceColor::Black));
    board.setPieceAt(7, 7, new Rook(PieceColor::Black));

    for (int col = 0; col < 8; ++col)
    {
        board.setPieceAt(6, col, new Pawn(PieceColor::Black));
    }

    moveNumber = 1;
    sideToPlayColor = PieceColor::White;
}

int Position::getMoveNumber() const 
{
    return moveNumber;
}

void Position::setMoveNumber(int num) 
{
    moveNumber = num;
}

bool Position::isWhiteToPlay() const
{
    return sideToPlayColor==PieceColor::White;
}

void Position::changeSideToPlay() 
{
    if (sideToPlayColor == PieceColor::White)
    {
        sideToPlayColor = PieceColor::Black;
    }
    else 
    {
        sideToPlayColor = PieceColor::White;
        //Black has played, so we increment the moves
        moveNumber++;
    }

}
PieceColor Position::getSideToPlay() const
{
    return sideToPlayColor;
}

const Board& Position::getBoard() const 
{
    return board;
}

Board& Position::getBoard() 
{
    return board;
}

bool Position::operator==(const Position& other) const
{
    return (board == other.board && moveNumber == other.moveNumber && sideToPlayColor == other.sideToPlayColor);
}

bool Position::operator!=(const Position& other) const 
{
    return !(*this == other);
}

bool Position::squareIsAttacked(int row, int col, PieceColor byColor) 
{
    for (int startRow = 0; startRow < 8; ++startRow) 
    {
        for (int startCol = 0; startCol < 8; ++startCol)
        {
            Piece* attacker = board.getPieceAt(startRow,startCol);
            if (attacker && attacker->getColor() == byColor) 
            {
                if (attacker->isValidMove(startRow,startCol,row,col,board))
                {
                    return true;
                }
            }
        }
    }
    return false;
}

bool Position::canShortCastle(PieceColor color) 
{
    int row = (color == PieceColor::White) ? 0 : 7;

    Piece* king = board.getPieceAt(row,Constants::KingCol);
    Piece* rook = board.getPieceAt(row,Constants::KingsideRookCol);

    if (king==nullptr ||rook==nullptr|| king->getType() != PieceType::King || rook->getType() != PieceType::Rook)
    {
        return false;
    }
    if (king->getHasMoved() || rook->getHasMoved())
    {
        return false;
    }

    // Squares between king and rook must be empty and not attacked
    for (int col = Constants::KingCol + 1; col < Constants::KingsideRookCol; col++)
    {
        if (board.getPieceAt(row, col)|| squareIsAttacked(row,col, color == PieceColor::White ? PieceColor::Black : PieceColor::White))
        {
            return false;
        }
    }

    // King must not be in check
    if (squareIsAttacked(row, Constants::KingCol, color == PieceColor::White ? PieceColor::Black : PieceColor::White))
    {
        return false;
    }

    return true;
}

bool Position::canLongCastle(PieceColor color)
{
    int row = (color == PieceColor::White) ? Constants::WhiteKingRow : Constants::BlackKingRow;

    Piece* king = board.getPieceAt(row, Constants::KingCol);
    Piece* rook = board.getPieceAt(row, Constants::QueensideRookCol);

    if (!king || !rook || king->getType() != PieceType::King || rook->getType() != PieceType::Rook)
    {
        return false;
    }

    if (king->getHasMoved() || rook->getHasMoved())
    {
        return false;
    }

    // Squares between rook and king:(must be empty)
    for (int col = Constants::QueensideRookCol + 1; col < Constants::KingCol; ++col)
    {
        if (board.getPieceAt(row, col))
        {
            return false;
        }

        if (squareIsAttacked(row, col, color == PieceColor::White ? PieceColor::Black : PieceColor::White))
        {
            return false;
        }
    }

    // Also check that king's original square is not attacked
    if (squareIsAttacked(row, Constants::KingCol, color == PieceColor::White ? PieceColor::Black : PieceColor::White))
    {
        return false;
    }

    return true;
}
