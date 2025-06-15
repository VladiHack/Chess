#include "App.h"


using namespace std;

void App::showMenu() const
{
    wcout << "1. New Game\n2. Load Game\n3. Exit\nChoose option: ";
}

bool App::handleMenuChoice(int choice,Game& game, Position*& position, bool& gameLoaded) const
{
    MenuCommand* command = nullptr;

    switch (choice) 
    {
    case Constants::OptionNewGame:
        command = new NewGameCommand();
        break;
    case Constants::OptionLoadGame:
        command = new LoadGameCommand();
        break;
    case Constants::OptionExit:
        command = new ExitMenuCommand();
        break;
    default:
        wcout << "Invalid choice.\n";
        return false;
    }

    bool result = command->execute(game, position, gameLoaded);
    delete command;  // Clean up
    return result;
}

bool App::parseMove(const MyString& input, int& fromRow, int& fromCol, int& toRow, int& toCol) const
{
    if (input.getSize() < Constants::INPUT_LEN || input[Constants::EMPTY_POSITION] != ' ') return false;

    char fromFile = input[0], fromRank = input[1];
    char toFile = input[3], toRank = input[4];

    if (fromFile < 'a' || fromFile > 'h' || toFile < 'a' || toFile > 'h') return false;
    if (fromRank < '1' || fromRank > '8' || toRank < '1' || toRank > '8') return false;

    fromCol = fromFile - 'a';
    fromRow = fromRank - '1';
    toCol = toFile - 'a';
    toRow = toRank - '1';

    return true;
}

bool App::processInput(const MyString& input, Game& game, Position* position, bool& gameEnd) const
{
    if (input == Constants::EXIT_COMMAND)
    {
        ExitCommand exitCmd;
        return exitCmd.execute(game,position,gameEnd);
    }
    if (input == Constants::SAVE_COMMAND) 
    {
        SaveCommand saveCmd;
        saveCmd.execute(game,position,gameEnd);
        return true; // continue game loop
    }
    if (input == Constants::SHORT_CASTLE_COMMAND) 
    {
        ShortCastleCommand shortCastleCmd;
        shortCastleCmd.execute(game,position,gameEnd);
        return true; //we continue the game loop
    }
    if (input == Constants::LONG_CASTLE_COMMAND) 
    {
        LongCastleCommand longCastleCmd;
        longCastleCmd.execute(game, position, gameEnd);
        return true;
    }

    // Regular move parsing
    int fromRow, fromCol, toRow, toCol;
    if (!parseMove(input, fromRow, fromCol, toRow, toCol)) 
    {
        wcout << "Invalid input format.\n";
        return true;
    }

    Board& board = position->getBoard();
    Piece* piece = board.getPieceAt(fromRow, fromCol);

    MoveCommand moveCmd(fromRow, fromCol, toRow, toCol, piece, board);
    if (moveCmd.execute(game, position, gameEnd)==false) 
    {
        //we continue the loop
        return true;
    }

    // Handle pawn promotion
    if (piece->getType() == PieceType::Pawn && ((piece->getColor() == PieceColor::White && toRow == Constants::BlackBackRank) ||
       (piece->getColor() == PieceColor::Black && toRow == Constants::WhiteBackRank))) 
    {
       PromotionCommand promoCommand(toRow, toCol, piece);
        promoCommand.execute(game, position, gameEnd);
    }
    wcout << "Move successful!\n";
    position->changeSideToPlay();
    game.addPosition(new Position(*position));

    // Check special game end conditions
    StalemateCommand stalemateCmd;
    ThreefoldRepetitionCommand threefoldCmd;
    CheckmateCommand checkmateCmd;
    InsufficientMaterialCommand insufficientMaterialCmd;

    if (threefoldCmd.execute(game, position, gameEnd))
    {
        return true;
    }
    if (checkmateCmd.execute(game, position, gameEnd))
    {
        return true;
    }
    if (stalemateCmd.execute(game, position, gameEnd))
    {
        return true;
    }
    if (insufficientMaterialCmd.execute(game, position, gameEnd))
    {
        return true;
    }

    return true;
}

void App::gameLoop(Game& game, Position* position) const
{
    bool gameEnd = false;
    while (!gameEnd) 
    {
        if (position->getSideToPlay() == PieceColor::White)
        {
            Utils::printChessBoardFromWhitePerspective(position->getBoard());
        }
        else 
        {
            Utils::printChessBoardFromBlackPerspective(position->getBoard());
        }      
        wcout << "\nEnter your move (e.g. 'e2 e4', '0-0', '0-0-0'), 'save', 'exit': ";
        MyString input;
        input.readLine();

        if (!processInput(input, game, position, gameEnd))
        {
            break;
        }
    }

    if (position->getSideToPlay() == PieceColor::White)
    {
        Utils::printChessBoardFromWhitePerspective(position->getBoard());
    }
    else
    {
        Utils::printChessBoardFromBlackPerspective(position->getBoard());
    }
}

void App::build() 
{
    Game game;
    Position* position = nullptr;
    bool gameLoaded = false;

    while (true)
    {
        showMenu();
        int choice;
        cin >> choice;
        cin.ignore();

        if (!handleMenuChoice(choice, game, position, gameLoaded)) 
        {
            return;  // Exit app
        }

        if (gameLoaded)
        {
            break;
        }
    }

    gameLoop(game, position);

    delete position;
}
