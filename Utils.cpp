#include "Utils.h"

namespace Utils {

    void setColor(int textColor, int bgColor)
    {
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        SetConsoleTextAttribute(hConsole, textColor + (bgColor << 4));
    }

    void printChessBoardFromWhitePerspective(const Board& board)
    {
        _setmode(_fileno(stdout), _O_U16TEXT);

        std::wcout << L"  a b c d e f g h" << std::endl;

        for (int row = Constants::BlackBackRank; row >= 0; row--)
        {
            std::wcout << (row + 1) << L" ";
            for (int col = 0; col < Constants::COLS; col++)
            {
                bool isWhiteSquare = (row + col) % 2 == 0;
                const Piece* piece = board.getPieceAt(row, col);
                int bgColor = isWhiteSquare ? Constants::LightSquaresColor : Constants::DarkSquaresColor;

                if (piece) {
                    int pieceColor = (piece->getColor() == PieceColor::White) ? Constants::WhitePiecesColor : Constants::BlackPiecesColor;
                    setColor(pieceColor, bgColor);
                    std::wcout << piece->getSymbol() << L" ";
                }
                else
                {
                    setColor(bgColor, bgColor);
                    std::wcout << L"  ";
                }
            }
            setColor(Constants::WhitePiecesColor, Constants::BlackPiecesColor);
            std::wcout << row + 1 << std::endl;
        }

        std::wcout << L"  a b c d e f g h" <<std::endl;
        _setmode(_fileno(stdout), _O_TEXT);
    }
    //TO DO (Rewrite the logic)
    void printChessBoardFromBlackPerspective(const Board& board)
    {
        _setmode(_fileno(stdout), _O_U16TEXT);

        std::wcout << L"  h g f e d c b a" << std::endl;  // Reversed file labels

        for (int row = 0; row <= Constants::BlackBackRank; row++)  // Start from white's back rank
        {
            std::wcout << (row + 1) << L" ";
            for (int col = Constants::COLS - 1; col >= 0; col--)  // Reverse column order
            {
                bool isWhiteSquare = (row + col) % 2 == 0;
                const Piece* piece = board.getPieceAt(row, col);
                int bgColor = isWhiteSquare ? Constants::LightSquaresColor : Constants::DarkSquaresColor;

                if (piece) {
                    int pieceColor = (piece->getColor() == PieceColor::White) ? Constants::WhitePiecesColor : Constants::BlackPiecesColor;
                    setColor(pieceColor, bgColor);
                    std::wcout << piece->getSymbol() << L" ";
                }
                else {
                    setColor(bgColor, bgColor);
                    std::wcout << L"  ";
                }
            }
            setColor(Constants::WhitePiecesColor, Constants::BlackPiecesColor);
            std::wcout << row + 1 << std::endl;
        }

        std::wcout << L"  h g f e d c b a" << std::endl;  // Reversed file labels
        _setmode(_fileno(stdout), _O_TEXT);
    }

} 
