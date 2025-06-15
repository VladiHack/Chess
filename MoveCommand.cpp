#include "MoveCommand.h"
#include <iostream>

MoveCommand::MoveCommand(int fromRow, int fromCol, int toRow, int toCol, Piece* piece, Board& board)
    : fromRow(fromRow), fromCol(fromCol), toRow(toRow), toCol(toCol), piece(piece), board(board) {}

bool MoveCommand::execute(Game& game, Position* position, bool& gameEnd) const
{
    if (!piece) 
    {
        std::wcout << "No piece at source square.\n";
        return false;  // Command failed
    }

    if (position->getSideToPlay() != piece->getColor()) 
    {
        std::wcout << "It's not your turn!\n";
        return false;  // Command failed
    }

    if (!piece->isValidMove(fromRow, fromCol, toRow, toCol, board))
    {
        std::wcout << "Invalid move for this piece.\n";
        return false;  // Command failed
    }

    if (!position->isLegalMove(fromRow, fromCol, toRow, toCol)) 
    {
        std::wcout << "Move is not legal (you are in check or will be in check).\n";
        return false;  // Command failed
    }

    board.play(fromRow, fromCol, toRow, toCol, piece);
    return true;  // Command succeeded
}