#pragma once
#include "LoadGameCommand.h"

bool LoadGameCommand::execute(Game& game, Position*& position, bool& gameLoaded) const  
{
    if (game.loadFromFile(Constants::FILE_NAME) && game.getHistory().getSize() > 0)
    {
     position = new Position(*game.getHistory().back());
     gameLoaded = true;
     std::wcout << "Game loaded successfully!\n";
     return true;
    }

    std::wcout << "Failed to load game. Starting new game.\n";
    NewGameCommand newGameCmd;
    return newGameCmd.execute(game, position, gameLoaded);
}
