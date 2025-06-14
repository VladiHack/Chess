// ThreefoldRepetitionCommand.h
#pragma once
#include "ThreefoldRepetitionCommand.h"

 bool ThreefoldRepetitionCommand::isConditionMet(Game& game, Position* position) const 
{
       return game.isThreefoldRepetition();
}
 void ThreefoldRepetitionCommand::handleCondition(Position* position) const  
 {
     // Note: position parameter is available but not used here
     std::wcout << L"Draw by threefold repetition!\n";
 }
