#include "SaveCommand.h"

bool SaveCommand::execute(Game& game, Position* position, bool& gameEnd) const 
{
    if (game.saveToFile(Constants::FILE_NAME)) 
    {
        std::wcout << "Game saved successfully!\n";
    }
    else 
    {
        std::wcout << "Failed to save game.\n";
    }
    return true;
}