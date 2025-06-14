#include "ShortCastleCommand.h"

bool ShortCastleCommand::execute(Game& game, Position* position, bool& gameEnd) const
{
    Board& board = position->getBoard();
    PieceColor currentColor = position->isWhiteToPlay() ? PieceColor::White : PieceColor::Black;
    int row = (currentColor == PieceColor::White) ? Constants::WhiteBackRank : Constants::BlackBackRank;

    if (position->canShortCastle(currentColor)) 
    {
        board.play(row, Constants::KingCol, row, Constants::KingShortCastleCol, board.getPieceAt(row, Constants::KingCol));
        board.play(row, Constants::KingsideRookCol, row, Constants::RookShortCastleCol, board.getPieceAt(row, Constants::KingsideRookCol));
        std::wcout << "Short castle successful!\n";
        position->changeSideToPlay();
        game.addPosition(new Position(*position));
    }
    else 
    {
        std::wcout << "Cannot perform short castle.\n";
    }
    return true;
}