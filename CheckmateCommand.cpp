// CheckmateCommand.h
#pragma once
#include "CheckmateCommand.h"


bool CheckmateCommand::isConditionMet(Game& game, Position* position) const 
{
    return position->isCheckMate(position->getSideToPlay());
}
void CheckmateCommand::handleCondition(Position* position) const  
{
  std::wcout << "Checkmate! " << (position->getSideToPlay() == PieceColor::White ? "Black" : "White")
            << " wins!\n";
}
