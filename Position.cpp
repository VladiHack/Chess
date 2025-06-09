#include "Position.h"


Position::Position(): board(), sideToPlayColor(PieceColor::White), moveNumber(1) 
{
    setStartingPosition();
}


Position::Position(const Position& other)
    : board(other.board), moveNumber(other.moveNumber), sideToPlayColor(other.getSideToPlay()) {}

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
    board.setPieceAt(Constants::WhiteBackRank, Constants::QueensideRookCol, new Rook(PieceColor::White));
    board.setPieceAt(Constants::WhiteBackRank, Constants::QueensideKnightCol, new Knight(PieceColor::White));
    board.setPieceAt(Constants::WhiteBackRank, Constants::QueensideBishopCol, new Bishop(PieceColor::White));
    board.setPieceAt(Constants::WhiteBackRank, Constants::QueenCol, new Queen(PieceColor::White));
    board.setPieceAt(Constants::WhiteBackRank, Constants::KingCol, new King(PieceColor::White));
    board.setPieceAt(Constants::WhiteBackRank, Constants::KingsideBishopCol, new Bishop(PieceColor::White));
    board.setPieceAt(Constants::WhiteBackRank, Constants::KingsideKnightCol, new Knight(PieceColor::White));
    board.setPieceAt(Constants::WhiteBackRank, Constants::KingsideRookCol, new Rook(PieceColor::White));

    for (int col = 0; col < Constants::COLS; ++col)
    {
        board.setPieceAt(Constants::WhitePawnRow, col, new Pawn(PieceColor::White));
    }

    // Black pieces
    board.setPieceAt(Constants::BlackBackRank, Constants::QueensideRookCol, new Rook(PieceColor::Black));
    board.setPieceAt(Constants::BlackBackRank, Constants::QueensideKnightCol, new Knight(PieceColor::Black));
    board.setPieceAt(Constants::BlackBackRank, Constants::QueensideBishopCol, new Bishop(PieceColor::Black));
    board.setPieceAt(Constants::BlackBackRank, Constants::QueenCol, new Queen(PieceColor::Black));
    board.setPieceAt(Constants::BlackBackRank, Constants::KingCol, new King(PieceColor::Black));
    board.setPieceAt(Constants::BlackBackRank, Constants::KingsideBishopCol, new Bishop(PieceColor::Black));
    board.setPieceAt(Constants::BlackBackRank, Constants::KingsideKnightCol, new Knight(PieceColor::Black));
    board.setPieceAt(Constants::BlackBackRank, Constants::KingsideRookCol, new Rook(PieceColor::Black));

    for (int col = 0; col < Constants::COLS; ++col)
    {
        board.setPieceAt(Constants::BlackPawnRow, col, new Pawn(PieceColor::Black));
    }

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
    for (int startRow = 0; startRow < Constants::ROWS; ++startRow) 
    {
        for (int startCol = 0; startCol < Constants::COLS; ++startCol)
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
