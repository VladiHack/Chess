#include <iostream>
#include <windows.h>
#include <io.h>
#include <fcntl.h>
#include "Game.h"

using namespace std;

void setColor(int textColor, int bgColor) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, textColor + (bgColor << 4));
}

void printChessBoard(const Board& board) {
    // Set Unicode mode
    _setmode(_fileno(stdout), _O_U16TEXT);

    // Print column labels at top
    wcout << L"  a b c d e f g h" << endl;

    for (int row = Constants::BlackBackRank; row >= 0; row--) {
        wcout << (row + 1) << L" "; // Row numbering

        for (int col = 0; col < Constants::COLS; col++)
        {
            bool isWhiteSquare = (row + col) % 2 == 0;
            const Piece* piece = board.getPieceAt(row, col);

            // Set background color (dark red or light gray)
            int bgColor = isWhiteSquare ? Constants::LightSquaresColor : Constants::DarkSquaresColor; 

            if (piece)
            {
                // Set piece color (white pieces bright white, black pieces dark gray)
                int pieceColor = (piece->getColor() == PieceColor::White) ? Constants::WhitePiecesColor : Constants::BlackPiecesColor; 
                setColor(pieceColor, bgColor);
                wcout << piece->getSymbol() << L" ";
            }
            else {
                // Empty square - just show background
                setColor(bgColor, bgColor); // Same color for text and background
                wcout << L"  ";
            }
        }

        setColor(Constants::WhitePiecesColor, Constants::BlackPiecesColor); // Reset color
        wcout << row + 1 << endl; // Row numbering on right side
    }

    // Print column labels at bottom
    wcout << L"  a b c d e f g h" << endl;

    // Reset mode
    _setmode(_fileno(stdout), _O_TEXT);
}

bool parseMove(const char* input, int& fromRow, int& fromCol, int& toRow, int& toCol) {
    if (strlen(input) < 5 || input[2] != ' ')
        return false;

    char fromFile = input[0];
    char fromRank = input[1];
    char toFile = input[3];
    char toRank = input[4];

    if (fromFile < 'a' || fromFile > 'h' || toFile < 'a' || toFile > 'h') return false;
    if (fromRank < '1' || fromRank > '8' || toRank < '1' || toRank > '8') return false;

    fromCol = fromFile - 'a';
    fromRow = fromRank - '1';
    toCol = toFile - 'a';
    toRow = toRank - '1';

    return true;
}

void showMenu() {
    cout << "1. New Game\n";
    cout << "2. Load Game\n";
    cout << "3. Exit\n";
    cout << "Choose option: ";
}

int main() {
    Game game;
    Position* position = nullptr;
    bool gameLoaded = false;

    // Main menu
    while (true) {
        showMenu();
        int choice;
        cin >> choice;
        cin.ignore(); // Clear newline

        if (choice == Constants::OptionNewGame)
        {
            // New game
            position = new Position();
            position->setStartingPosition();
            game = Game(); // Reset game
            game.addPosition(new Position(*position));
            gameLoaded = true;
            break;
        }
        else if (choice == Constants::OptionLoadGame) 
        {
            // Load game
            if (game.loadFromFile(Constants::FILE_NAME)) 
            {
                if (game.getHistory().getSize() > 0) 
                {
                    position = new Position(*game.getHistory().back());
                    gameLoaded = true;
                    cout << "Game loaded successfully!\n";
                    break;
                }
            }
            cout << "Failed to load game. Starting new game.\n";
            position = new Position();
            position->setStartingPosition();
            game = Game(); // Reset game
            game.addPosition(new Position(*position));
            gameLoaded = true;
            break;
        }
        else if (choice == Constants::OptionExit) 
        {
            cout << "Exit.\n";
            return 0;
        }
        else 
        {
            cout << "Invalid choice.\n";
            return 0;
        }
    }

    // Main game loop
    while (gameLoaded) {
        printChessBoard(position->getBoard());

        cout << "\nEnter your move (e.g. 'e2 e4', '0-0', '0-0-0'), 'save', 'exit': ";
        char input[Constants::INPUT_LEN];
        cin.getline(input, Constants::INPUT_LEN);

        if (strcmp(input, "exit") == 0) 
        {
            break;
        }
        else if (strcmp(input, "save") == 0)
        {
            if (game.saveToFile(Constants::FILE_NAME)) 
            {
                cout << "Game saved successfully to " << Constants::FILE_NAME << "!\n";
            }
            else
            {
                cout << "Failed to save game.\n";
            }
            continue;
        }

        Board& board = position->getBoard();
        PieceColor currentColor = position->isWhiteToPlay() ? PieceColor::White : PieceColor::Black;
        int row = (currentColor == PieceColor::White) ? Constants::WhiteBackRank : Constants::BlackBackRank;

        // Handle short castle
        if (strcmp(input, "0-0") == 0) {
            if (position->canShortCastle(currentColor)) {
                Piece* king = board.getPieceAt(row, Constants::KingCol);
                Piece* rook = board.getPieceAt(row, Constants::KingsideRookCol);

                // move king
                board.play(row, Constants::KingCol, row, Constants::KingShortCastleCol, king);

                // move rook
                board.play(row, Constants::KingsideRookCol, row, Constants::RookShortCastleCol, rook);

                cout << "Short castle successful!\n";
                position->changeSideToPlay();
                game.addPosition(new Position(*position));
                continue;
            }
            else {
                cout << "Cannot perform short castle.\n";
                continue;
            }
        }

        // Handle long castle
        if (strcmp(input, "0-0-0") == 0) 
        {
            if (position->canLongCastle(currentColor)) 
            {
                Piece* king = board.getPieceAt(row, Constants::KingCol);
                Piece* rook = board.getPieceAt(row, Constants::QueensideRookCol);

                // move king
                board.play(row, Constants::KingCol, row, Constants::KingLongCastleCol, king);

                // move rook
                board.play(row, Constants::QueensideRookCol, row, Constants::RookLongCastleCol, rook);

                cout << "Long castle successful!\n";
                position->changeSideToPlay();
                game.addPosition(new Position(*position));
                continue;
            }
            else 
            {
                cout << "Cannot perform long castle.\n";
                continue;
            }
        }

        // Normal move
        int fromRow, fromCol, toRow, toCol;
        if (!parseMove(input, fromRow, fromCol, toRow, toCol)) 
        {
            cout << "Invalid input format. Use format like 'e2 e4' or '0-0' for castling.\n";
            continue;
        }

        Piece* piece = board.getPieceAt(fromRow, fromCol);
        if (!piece)
        {
            cout << "No piece at source square.\n";
            continue;
        }

        if (position->getSideToPlay() != piece->getColor()) 
        {
            cout << "It's not your turn!\n";
            continue;
        }

        if (!piece->isValidMove(fromRow, fromCol, toRow, toCol, board)) 
        {
            cout << "Invalid move for this piece.\n";
            continue;
        }

        if (!position->isLegalMove(fromRow, fromCol, toRow, toCol)) 
        {
            cout << "You are in check or this move puts you in check!\n";
            continue;
        }

        // Execute move
        board.play(fromRow, fromCol, toRow, toCol, piece);

        // Check for promotion
        if (piece->getType() == PieceType::Pawn &&
            ((piece->getColor() == PieceColor::White && toRow == Constants::BlackBackRank) ||
                (piece->getColor() == PieceColor::Black && toRow == Constants::WhiteBackRank))) 
        {

            cout << "Promote to (q, r, b, n): ";
            char choice;
            cin >> choice;
            cin.ignore(); // Clear newline

            PieceType promoteTo;
            switch (tolower(choice)) {
            case 'q': promoteTo = PieceType::Queen; break;
            case 'r': promoteTo = PieceType::Rook; break;
            case 'b': promoteTo = PieceType::Bishop; break;
            case 'n': promoteTo = PieceType::Knight; break;
            default:
                cout << "Invalid choice, defaulting to Queen.\n";
                promoteTo = PieceType::Queen;
            }

            position->promotePawnIfNeeded(toRow, toCol, promoteTo);
        }

        cout << "Move successful!\n";
        position->changeSideToPlay();
        game.addPosition(new Position(*position));

        // Check game end conditions
        if (game.isThreefoldRepetition()) {
            cout << "Draw by threefold repetition!\n";
            printChessBoard(position->getBoard());
            break;
        }
        if (position->isCheckMate(position->getSideToPlay())) {
            cout << "Checkmate! " << (position->getSideToPlay() == PieceColor::White ? "Black" : "White") << " wins!\n";
            printChessBoard(position->getBoard());
            break;
        }
        if (position->isStalemate(position->getSideToPlay())) {
            cout << "Stalemate! Game ends in draw.\n";
            printChessBoard(position->getBoard());
            break;
        }
        if (position->isInsufficientMaterial()) {
            cout << "Draw by insufficient material!\n";
            printChessBoard(position->getBoard());
            break;
        }
    }

    if (position) 
    {
        delete position;
    }

    return 0;
}