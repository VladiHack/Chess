#pragma once
#include "Utils.h"
#include "MyString.h"
#include "Game.h"
#include "PromotionCommand.h"
#include "MoveCommand.h"
#include "CheckmateCommand.h"
#include "ThreefoldRepetitionCommand.h"
#include "StalemateCommand.h"
#include "InsufficientMaterialCommand.h"
#include "ExitCommand.h"
#include "SaveCommand.h"
#include "ShortCastleCommand.h"
#include "LongCastleCommand.h"
#include "NewGameCommand.h"
#include "LoadGameCommand.h"
#include "ExitMenuCommand.h"

class App 
{
public:
    void build();
private:
    void showMenu() const;
    bool handleMenuChoice(int choice,Game& game, Position*& position, bool& gameLoaded) const;
    void gameLoop(Game& game, Position* position) const;
    bool processInput(const MyString& input, Game& game, Position* position, bool& gameEnd)const;

    bool parseMove(const MyString& input, int& fromRow, int& fromCol, int& toRow, int& toCol)const;
};
