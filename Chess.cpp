#include <iostream>
#include <windows.h>
#include <io.h>
#include <fcntl.h>
#include "Board.h"

using namespace std;

void setColor(int textColor, int bgColor) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, textColor + (bgColor << 4));
}
void printChessBoard(const Board& board) {
    // Set Unicode mode
    _setmode(_fileno(stdout), _O_U16TEXT);

    // Print the board
    for (int row = 8; row >= 1; row--) {
        wcout << row << L" ";  // Row number and space

        for (int col = 1; col <= 8; col++) 
        {
            bool isWhiteSquare = (row + col) % 2 == 0;
            setColor(15, isWhiteSquare ? 8 : 4);

            const Piece* piece = board.getPieceAt(row-1, col-1);
            if (piece != nullptr)
            {
                // Print symbol with exactly one following space
                wcout << piece->getSymbol() << L' ';
            }
            else 
            {
                // Print two spaces for empty square
                wcout << L"  ";
            }
        }

        setColor(15, 0);  // Reset color
        wcout << endl;
    }

    // Print file letters
    wcout << L"  a b c d e f g h\n";

    // Reset mode
    _setmode(_fileno(stdout), _O_TEXT);
}
// Parses move string like "e2 e4"
bool parseMove(const char* input, int& fromRow, int& fromCol, int& toRow, int& toCol) {
    if (strlen(input) < 5 || input[2] != ' ')
        return false;

    char fromFile = input[0];
    char fromRank = input[1];
    char toFile = input[3];
    char toRank = input[4];

    if (fromFile < 'a' || fromFile > 'h' || toFile < 'a' || toFile > 'h') return false;
    if (fromRank < '1' || fromRank > '8' || toRank < '1' || toRank > '8') return false;

    fromCol = fromFile - 'a' + 1;
    fromRow = fromRank - '0';
    toCol = toFile - 'a' + 1;
    toRow = toRank - '0';

    return true;
}

int main() 
{
    Board board;
    board.setInitialPosition();

    while (true)
    {
        printChessBoard(board);

        cout << "\nEnter your move (e.g. e2 e4) or 'exit': ";
        char input[10];
        cin.getline(input, 10);

        if (strcmp(input, "exit") == 0)
            break;

        int fromRow, fromCol, toRow, toCol;
        if (!parseMove(input, fromRow, fromCol, toRow, toCol)) {
            cout << "Invalid input format. Use format like e2 e4.\n";
            continue;
        }

        Piece* piece = board.getPieceAt(fromRow-1, fromCol-1);
        if (!piece) {
            cout << "No piece at source square.\n";
            continue;
        }

        if (!piece->isValidMove(fromRow - 1, fromCol - 1, toRow - 1, toCol - 1, board)) 
        {
            cout << "Invalid move for this piece.\n";
            continue;
        }

        // Execute move
        board.setPieceAt(toRow, toCol, piece);
        board.setPieceAt(fromRow, fromCol, nullptr);

        cout << "Move successful!\n";
    }

    return 0;
}
