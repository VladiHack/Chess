    #include "Pawn.h"

    Pawn::Pawn(PieceColor color)
        : Piece(color, PieceType::Pawn, (color == PieceColor::White) ? L'♙' : L'♙') {}

    //L'♙' : L'♟'

    bool Pawn::isValidMove(int fromRow, int fromCol, int toRow, int toCol, const Board& board) const
    {
        if (isOutOfBoard(Constants::ROWS, Constants::COLS, toRow, toCol) || remainsOnTheSameSquare(fromRow, fromCol, toRow, toCol))
        {
            return false;
        }


        int direction = (color == PieceColor::White) ? 1 : -1;
        int startRow = (color == PieceColor::White) ? 1 : 6;

        // Basic forward move
        if (fromCol == toCol)
        {
            // Single step forward
            if (toRow - fromRow == direction && board.getPieceAt(toRow, toCol) == nullptr)
            {
                return true;
            }

            // Double step from starting position
            if ((fromRow == startRow) && (toRow - fromRow == 2*direction))
            {
                //Check if there are other pieces on the way
                if (board.getPieceAt(fromRow + direction, fromCol) == nullptr && board.getPieceAt(toRow, toCol) == nullptr)
                {
                    return true;
                }

            }
        }

        // Capture diagonally
        if (absVal(toCol - fromCol) == 1 && toRow - fromRow == direction)
        {
            Piece* target = board.getPieceAt(toRow, toCol);
            if (target != nullptr && target->getColor() != color)
            {
                return true;
            }
            //en passant check
            if (board.getPieceAt(toRow, toCol) == nullptr) 
            {
                int capturedPawnRow = fromRow; // Same row as pawn before move
                int capturedPawnCol = toCol;

                Piece* adjacent = board.getPieceAt(capturedPawnRow, capturedPawnCol);
                if (adjacent && adjacent->getType() == PieceType::Pawn &&
                    adjacent->getColor() != color &&
                 adjacent->getHasMoved())
                {
                    return true;
                }
            }
        }

        return false;
    }
    Pawn* Pawn::clone() const 
    {
        return new Pawn(*this);
    }

    void Pawn::setHasMoved(int rowFrom, int colFrom, int rowTo, int colTo) 
    {
        if (isDoubleJumpMove(rowFrom, colFrom, rowTo, colTo))
        {
            hasJustDoubleMoved = true;
        }
        else 
        {
            hasJustDoubleMoved = false;
        }
    }

    bool Pawn::getHasMoved() const 
    {
        return hasJustDoubleMoved;
    }
