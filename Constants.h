#pragma once
#include "MyString.h"

namespace Constants {

    static constexpr const char* FILE_NAME = "game.dat";

    constexpr int BoardSize = 8;

    constexpr int ROWS = 8;
    constexpr int COLS = 8;

    // King starting positions
    constexpr int WhiteKingRow = 0;
    constexpr int BlackKingRow = 7;
    constexpr int KingCol = 4;

    // Rook starting positions
    constexpr int KingsideRookCol = 7;
    constexpr int QueensideRookCol = 0;

    // Queen starting positions
    constexpr int WhiteQueenRow = 0;
    constexpr int BlackQueenRow = 7;
    constexpr int QueenCol = 3;

    // Knight starting positions
    constexpr int KingsideKnightCol = 6;
    constexpr int QueensideKnightCol = 1;

    // Bishop starting positions
    constexpr int KingsideBishopCol = 5;
    constexpr int QueensideBishopCol = 2;

    // Pawn starting rows
    constexpr int WhitePawnRow = 1;
    constexpr int BlackPawnRow = 6;

    // Full rows for major pieces
    constexpr int WhiteBackRank = 0;
    constexpr int BlackBackRank = 7;

    //Icons 
    constexpr wchar_t WhiteBishopIcon = L'♗';
    constexpr wchar_t BlackBishopIcon = L'♝';

    constexpr wchar_t WhiteKingIcon = L'♔';
    constexpr wchar_t BlackKingIcon = L'♚';

    constexpr wchar_t WhiteKnightIcon = L'♘';
    constexpr wchar_t BlackKnightIcon = L'♞';

    constexpr wchar_t PawnIcon = L'♙';

    constexpr wchar_t WhiteQueenIcon = L'♕';
    constexpr wchar_t BlackQueenIcon = L'♛';

    constexpr wchar_t WhiteRookIcon = L'♖';
    constexpr wchar_t BlackRookIcon = L'♜';


    //Moves
    constexpr int DirectionWhitePiece = 1;
    constexpr int DirectionBlackPiece = -1;


    //Castle coordinates

    //Short castle
    constexpr int KingShortCastleCol = 6;
    constexpr int RookShortCastleCol = 5;

    //Long castle
    constexpr int KingLongCastleCol = 2;
    constexpr int RookLongCastleCol = 3;

    //Colors
    // 8=light gray, 4=dark red, 15=white, 0=black
    constexpr int LightSquaresColor = 8;
    constexpr int DarkSquaresColor = 4;
    constexpr int WhitePiecesColor = 15;
    constexpr int BlackPiecesColor = 0;

    //Game options
    constexpr int OptionNewGame = 1;
    constexpr int OptionLoadGame = 2;
    constexpr int OptionExit = 3;

    constexpr int BUFFER_LEN = 32;

    //Coordinates in format : square + ' ' + square
    constexpr int INPUT_LEN = 5;
    constexpr int EMPTY_POSITION = 2;

    //Commands
    const MyString EXIT_COMMAND = "exit";
    const MyString SAVE_COMMAND = "save";
    const MyString SHORT_CASTLE_COMMAND = "0-0";
    const MyString LONG_CASTLE_COMMAND = "0-0-0";

}

