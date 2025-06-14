#include "InsufficientMaterialCommand.h"

bool InsufficientMaterialCommand::isConditionMet(Game& game, Position* position) const 
{
    return position->isInsufficientMaterial();
}

void InsufficientMaterialCommand::handleCondition(Position* position) const 
{
    std::wcout << L"Draw due to insufficient material.\n";
}