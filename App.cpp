#include "App.h"
#include "Game.h"
#include "Position.h"
#include "Constants.h"
#include <iostream>
#include <windows.h>
#include <io.h>
#include <fcntl.h>

using namespace std;

// === UTILITY FUNCTIONS (can go in a Utils namespace later) ===

void setColor(int textColor, int bgColor)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, textColor + (bgColor << 4));
}

void printChessBoardFromWhitePerspective(const Board& board)
{
    _setmode(_fileno(stdout), _O_U16TEXT);

    wcout << L"  a b c d e f g h" << endl;

    for (int row = Constants::BlackBackRank; row >= 0; row--) 
    {
        wcout << (row + 1) << L" ";
        for (int col = 0; col < Constants::COLS; col++) 
        {
            bool isWhiteSquare = (row + col) % 2 == 0;
            const Piece* piece = board.getPieceAt(row, col);
            int bgColor = isWhiteSquare ? Constants::LightSquaresColor : Constants::DarkSquaresColor;

            if (piece) {
                int pieceColor = (piece->getColor() == PieceColor::White) ? Constants::WhitePiecesColor : Constants::BlackPiecesColor;
                setColor(pieceColor, bgColor);
                wcout << piece->getSymbol() << L" ";
            }
            else 
            {
                setColor(bgColor, bgColor);
                wcout << L"  ";
            }
        }
        setColor(Constants::WhitePiecesColor, Constants::BlackPiecesColor);
        wcout << row + 1 << endl;
    }

    wcout << L"  a b c d e f g h" << endl;
    _setmode(_fileno(stdout), _O_TEXT);
}
//TO DO (Rewrite the logic)
void printChessBoardFromBlackPerspective(const Board& board)
{
    _setmode(_fileno(stdout), _O_U16TEXT);

    wcout << L"  a b c d e f g h" << endl;

    for (int row = Constants::BlackBackRank; row >= 0; row--)
    {
        wcout << (row + 1) << L" ";
        for (int col = 0; col < Constants::COLS; col++)
        {
            bool isWhiteSquare = (row + col) % 2 == 0;
            const Piece* piece = board.getPieceAt(row, col);
            int bgColor = isWhiteSquare ? Constants::LightSquaresColor : Constants::DarkSquaresColor;

            if (piece) {
                int pieceColor = (piece->getColor() == PieceColor::White) ? Constants::WhitePiecesColor : Constants::BlackPiecesColor;
                setColor(pieceColor, bgColor);
                wcout << piece->getSymbol() << L" ";
            }
            else
            {
                setColor(bgColor, bgColor);
                wcout << L"  ";
            }
        }
        setColor(Constants::WhitePiecesColor, Constants::BlackPiecesColor);
        wcout << row + 1 << endl;
    }

    wcout << L"  a b c d e f g h" << endl;
    _setmode(_fileno(stdout), _O_TEXT);
}

bool parseMove(const char* input, int& fromRow, int& fromCol, int& toRow, int& toCol)
{
    if (strlen(input) < Constants::INPUT_LEN || input[Constants::EMPTY_POSITION] != ' ') return false;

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

void showMenu() 
{
    wcout << "1. New Game\n2. Load Game\n3. Exit\nChoose option: ";
}

// === MAIN APP LOGIC ===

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

        if (choice == Constants::OptionNewGame) {
            position = new Position();
            position->setStartingPosition();
            game = Game();
            game.addPosition(new Position(*position));
            gameLoaded = true;
            break;
        }
        else if (choice == Constants::OptionLoadGame) 
        {
            if (game.loadFromFile(Constants::FILE_NAME) && game.getHistory().getSize() > 0) 
            {
                position = new Position(*game.getHistory().back());
                gameLoaded = true;
                wcout << "Game loaded successfully!\n";
                break;
            }
            wcout << "Failed to load game. Starting new game.\n";
            position = new Position();
            position->setStartingPosition();
            game = Game();
            game.addPosition(new Position(*position));
            gameLoaded = true;
            break;
        }
        else if (choice == Constants::OptionExit) {
            wcout << "Exit.\n";
            return;
        }
        else {
            wcout << "Invalid choice.\n";
            return;
        }
    }

    while (gameLoaded) 
    {
        printChessBoardFromWhitePerspective(position->getBoard());

        wcout << "\nEnter your move (e.g. 'e2 e4', '0-0', '0-0-0'), 'save', 'exit': ";
        char input[Constants::BUFFER_LEN];
        cin.getline(input, Constants::BUFFER_LEN);

        if (strcmp(input, "exit") == 0) break;
        if (strcmp(input, "save") == 0) 
        {
            if (game.saveToFile(Constants::FILE_NAME))
            {
                wcout << "Game saved successfully to " << Constants::FILE_NAME << "!\n";
            }
            else
            {
                wcout << "Failed to save game.\n";
            }
            continue;
        }

        Board& board = position->getBoard();
        PieceColor currentColor = position->isWhiteToPlay() ? PieceColor::White : PieceColor::Black;
        int row = (currentColor == PieceColor::White) ? Constants::WhiteBackRank : Constants::BlackBackRank;

        if (strcmp(input, "0-0") == 0)
        {
            if (position->canShortCastle(currentColor)) 
            {
                board.play(row, Constants::KingCol, row, Constants::KingShortCastleCol, board.getPieceAt(row, Constants::KingCol));
                board.play(row, Constants::KingsideRookCol, row, Constants::RookShortCastleCol, board.getPieceAt(row, Constants::KingsideRookCol));
                wcout << "Short castle successful!\n";
                position->changeSideToPlay();
                game.addPosition(new Position(*position));
            }
            else 
            {
                wcout << "Cannot perform short castle.\n";
            }
            continue;
        }

        if (strcmp(input, "0-0-0") == 0) 
        {
            if (position->canLongCastle(currentColor)) 
            {
                board.play(row, Constants::KingCol, row, Constants::KingLongCastleCol, board.getPieceAt(row, Constants::KingCol));
                board.play(row, Constants::QueensideRookCol, row, Constants::RookLongCastleCol, board.getPieceAt(row, Constants::QueensideRookCol));
                wcout << "Long castle successful!\n";
                position->changeSideToPlay();
                game.addPosition(new Position(*position));
            }
            else
            {
                wcout << "Cannot perform long castle.\n";
            }
            continue;
        }

        int fromRow, fromCol, toRow, toCol;
        if (!parseMove(input, fromRow, fromCol, toRow, toCol))
        {
            wcout << "Invalid input format.\n";
            continue;
        }

        Piece* piece = board.getPieceAt(fromRow, fromCol);
        if (!piece) {
            wcout << "No piece at source square.\n";
            continue;
        }

        if (position->getSideToPlay() != piece->getColor()) {
            wcout << "It's not your turn!\n";
            continue;
        }

        if (!piece->isValidMove(fromRow, fromCol, toRow, toCol, board)) {
            wcout << "Invalid move for this piece.\n";
            continue;
        }

        if (!position->isLegalMove(fromRow, fromCol, toRow, toCol)) {
            wcout << "Move is not legal (you’re in check).\n";
            continue;
        }

        board.play(fromRow, fromCol, toRow, toCol, piece);

        if (piece->getType() == PieceType::Pawn &&
            ((piece->getColor() == PieceColor::White && toRow == Constants::BlackBackRank) ||
                (piece->getColor() == PieceColor::Black && toRow == Constants::WhiteBackRank))) {
            wcout << "Promote to (q, r, b, n): ";
            char choice;
            cin >> choice;
            cin.ignore();
            PieceType promoteTo;
            switch (tolower(choice)) {
            case 'q': promoteTo = PieceType::Queen; break;
            case 'r': promoteTo = PieceType::Rook; break;
            case 'b': promoteTo = PieceType::Bishop; break;
            case 'n': promoteTo = PieceType::Knight; break;
            default: promoteTo = PieceType::Queen; wcout << "Invalid choice, defaulting to Queen.\n";
            }
            position->promotePawnIfNeeded(toRow, toCol, promoteTo);
        }

        wcout << "Move successful!\n";
        position->changeSideToPlay();
        game.addPosition(new Position(*position));

        if (game.isThreefoldRepetition()) 
        {
            wcout << "Draw by threefold repetition!\n";
            break;
        }
        if (position->isCheckMate(position->getSideToPlay())) 
        {
            wcout << "Checkmate! " << (position->getSideToPlay() == PieceColor::White ? "Black" : "White") << " wins!\n";
            break;
        }
        if (position->isStalemate(position->getSideToPlay())) {
            wcout << "Stalemate!\n";
            break;
        }
        if (position->isInsufficientMaterial()) {
            wcout << "Draw due to insufficient material.\n";
            break;
        }
    }

    delete position;
}
