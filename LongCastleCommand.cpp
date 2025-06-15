#include "LongCastleCommand.h"

bool LongCastleCommand::execute(Game& game, Position* position, bool& gameEnd) const
{
    Board& board = position->getBoard();
    PieceColor currentColor = position->isWhiteToPlay() ? PieceColor::White : PieceColor::Black;
    int row = (currentColor == PieceColor::White) ? Constants::WhiteBackRank : Constants::BlackBackRank;

    if (position->canLongCastle(currentColor)) 
    {
        board.play(row, Constants::KingCol, row, Constants::KingLongCastleCol, board.getPieceAt(row, Constants::KingCol));
        board.play(row, Constants::QueensideRookCol, row, Constants::RookLongCastleCol, board.getPieceAt(row, Constants::QueensideRookCol));
        std::wcout << "Long castle successful!\n";
        position->changeSideToPlay();
        game.addPosition(new Position(*position));
    }
    else 
    {
        std::wcout << "Cannot perform long castle.\n";
    }
    return true;
}