#pragma once
#include "ExitMenuCommand.h"


bool ExitMenuCommand::execute(Game& game, Position*& position, bool& gameLoaded) const  
{
        std::wcout << "Exit.\n";
        return false; // Signals to exit the app
}
