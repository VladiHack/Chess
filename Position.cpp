#include "Position.h"


Position::Position(): board(), sideToPlayColor(PieceColor::White)
{
    setStartingPosition();
}


Position::Position(const Position& other)
    : board(other.board), sideToPlayColor(other.getSideToPlay()) {}

Position& Position::operator=(const Position& other) 
{
    if (this != &other)
    {
        board = other.board;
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
    return (board == other.board && sideToPlayColor == other.sideToPlayColor);
}

bool Position::operator!=(const Position& other) const 
{
    return !(*this == other);
}

bool Position::squareIsAttacked(int row, int col, PieceColor byColor) const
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

bool Position::canShortCastle(PieceColor color) const
{
    int row = (color == PieceColor::White) ? Constants::WhiteBackRank : Constants::BlackBackRank;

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

    if (hasEmptyInBetweenSquares(row, Constants::KingCol + 1, Constants::KingsideRookCol, color) == false)
    {
        return false;
    }
    // King must not be in check
    if (squareIsAttacked(row, Constants::KingCol, color == PieceColor::White ? PieceColor::Black : PieceColor::White))
    {
        return false;
    }

    return true;
}

bool Position::canLongCastle(PieceColor color) const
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
    if (hasEmptyInBetweenSquares(row, Constants::QueensideRookCol + 1, Constants::KingCol, color) == false)
    {
        return false;
    }
    // Also check that king's original square is not attacked
    if (squareIsAttacked(row, Constants::KingCol, color == PieceColor::White ? PieceColor::Black : PieceColor::White))
    {
        return false;
    }

    return true;
}

bool Position::hasLegalMoves(PieceColor color) const
{
    for (int fromRow = 0; fromRow < Constants::ROWS; ++fromRow)
    {
        for (int fromCol = 0; fromCol < Constants::COLS; ++fromCol)
        {
            Piece* piece = board.getPieceAt(fromRow, fromCol);
            if (piece && piece->getColor() == color)
            {
                for (int toRow = 0; toRow < Constants::ROWS; ++toRow)
                {
                    for (int toCol = 0; toCol < Constants::COLS; ++toCol)
                    {
                        if (piece->isValidMove(fromRow, fromCol, toRow, toCol, board))
                        {
                            Position copy = *this;
                            Piece* movingPiece = copy.board.getPieceAt(fromRow, fromCol);
                            copy.board.play(fromRow, fromCol, toRow, toCol, movingPiece->clone());

                            if (!copy.isInCheck(color))
                            {
                                return true;
                            }
                        }
                    }
                }
            }
        }
    }

    return false;
}

bool Position::isInCheck(PieceColor color) const
{
    int rowKing = 0;
    int colKing = 0;
    this->board.getKingCoordinates(rowKing, colKing, color);
    if (color == PieceColor::White)
    {
        return squareIsAttacked(rowKing, colKing, PieceColor::Black);
    }
    else 
    {
        return squareIsAttacked(rowKing, colKing, PieceColor::White);
    }
}

bool Position::isLegalMove(int rowFrom, int colFrom, int rowTo, int colTo) const
{
    if (isOutOfBoard(Constants::ROWS, Constants::COLS, rowTo, colTo) || remainsOnTheSameSquare(rowFrom,colFrom,rowTo,colTo))
    {
        return false;
    }

    Position copy = *this;
    Piece* movingPiece = copy.board.getPieceAt(rowFrom, colFrom);
    if (movingPiece)
    {
        copy.board.play(rowFrom, colFrom, rowTo, colTo, movingPiece->clone());

        if (!copy.isInCheck(movingPiece->getColor()))
        {
            return true;
        }
    }

    return false;

}

bool Position::isCheckMate(PieceColor color) const
{
    return !hasLegalMoves(color) && isInCheck(color);
}
bool Position::isStalemate(PieceColor color) const
{
    return !hasLegalMoves(color) && !isInCheck(color);
}

void Position::promotePawnIfNeeded(int row, int col, PieceType promoteTo) 
{
    Piece* piece = board.getPieceAt(row, col);
    if (!piece || piece->getType() != PieceType::Pawn)
    {
        return;
    }
    // Check if the pawn reached promotion rank
    if ((piece->getColor() == PieceColor::White && row == Constants::BlackBackRank) || (piece->getColor() == PieceColor::Black && row == Constants::WhiteBackRank)) 
    {

        PieceColor color = piece->getColor();
        Piece* newPiece = nullptr;
        switch (promoteTo) 
        {
        case PieceType::Queen:
            newPiece = new Queen(color);
            break;
        case PieceType::Rook:
            newPiece = new Rook(color);
            break;
        case PieceType::Bishop:
            newPiece = new Bishop(color);
            break;
        case PieceType::Knight:
            newPiece = new Knight(color);
            break;
        default:
            newPiece = new Queen(color); 
            break;
        }

        board.setPieceAt(row, col, newPiece);
    }
}

bool Position::isInsufficientMaterial() const 
{
    int whitePiecesCount = 0;
    int blackPiecesCount = 0;
    int whiteKnights = 0;
    int blackKnights = 0;
    int whiteBishops = 0;
    int blackBishops = 0;
    bool whiteHasPawnOrMajor = false; 
    bool blackHasPawnOrMajor = false;

    for (int row = 0; row < Constants::ROWS; ++row) 
    {
        for (int col = 0; col < Constants::COLS; ++col) 
        {
            Piece* piece = board.getPieceAt(row, col);
            if (!piece) continue;

            PieceType type = piece->getType();
            if (piece->getColor() == PieceColor::White) 
            {
                whitePiecesCount++;
                if (type == PieceType::Knight)
                {
                    whiteKnights++;
                }
                else if (type == PieceType::Bishop)
                {
                    whiteBishops++;
                }
                else if (type == PieceType::Pawn || type == PieceType::Rook || type == PieceType::Queen) 
                {
                    whiteHasPawnOrMajor = true;
                }
            }
            else {
                blackPiecesCount++;
                if (type == PieceType::Knight)
                {
                    blackKnights++;
                }
                else if (type == PieceType::Bishop)
                {
                    blackBishops++;
                }
                else if (type == PieceType::Pawn || type == PieceType::Rook || type == PieceType::Queen)
                {
                    blackHasPawnOrMajor = true;
                }
            }
        }
    }

    // If one player has a pawn or a major piece, he can deliver checkmate
    if (whiteHasPawnOrMajor || blackHasPawnOrMajor)
    {
        return false;
    }

    // Cases with insufficient material:
    // 1. King against king
    if (whitePiecesCount == 1 && blackPiecesCount == 1)
    {
        return true;
    }

    // 2. King with 1 minor piece
    if (whitePiecesCount == 2 ||  blackPiecesCount == 2 )
    {
        return true;
    }

    // 3. King and 2 knights is a draw
    if ((whitePiecesCount == 3 && whiteKnights == 2 && blackPiecesCount == 1) ||
        (blackPiecesCount == 3 && blackKnights == 2 && whitePiecesCount == 1)) {
        return true; 
    }


    return false;
}

void Position::setSideToPlayColor(PieceColor color)
{
    sideToPlayColor = color;
}

bool Position::hasEmptyInBetweenSquares(int row,int colStart,int colFinish, PieceColor color) const
{
    for (int col = colStart; col < colFinish; ++col)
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
    return true;
}