// PromotionCommand.cpp
#include "PromotionCommand.h"
#include <iostream>
#include "Constants.h"

PromotionCommand::PromotionCommand(int toRow, int toCol, Piece* piece)
    : toRow(toRow), toCol(toCol), piece(piece) {
}

bool PromotionCommand::execute(Game& game, Position* position, bool& gameEnd) const
{
    if (piece->getType() != PieceType::Pawn) 
    {
        return true; // Not a pawn, no promotion needed
    }

    std::wcout << "Promote to (q, r, b, n): ";
    char choice;
    std::cin >> choice;
    std::cin.ignore();

    PieceType promoteTo;
    switch (tolower(choice)) {
    case 'q': promoteTo = PieceType::Queen; break;
    case 'r': promoteTo = PieceType::Rook; break;
    case 'b': promoteTo = PieceType::Bishop; break;
    case 'n': promoteTo = PieceType::Knight; break;
    default:
        promoteTo = PieceType::Queen;
        std::wcout << "Invalid choice, defaulting to Queen.\n";
    }

    position->promotePawnIfNeeded(toRow, toCol, promoteTo);
    return true;
}