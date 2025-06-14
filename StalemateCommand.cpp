#pragma once
#include "StalemateCommand.h"


bool StalemateCommand::isConditionMet(Game& game, Position* position) const  
{
  return position->isStalemate(position->getSideToPlay());
}

void StalemateCommand::handleCondition(Position* position) const
{
     std::wcout << "Stalemate!\n";
}
