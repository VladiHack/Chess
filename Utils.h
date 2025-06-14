#pragma once

#include "Board.h"
#include "Constants.h"
#include "Piece.h"
#include <iostream>
#include <windows.h>
#include <io.h>
#include <fcntl.h>

namespace Utils {

	void setColor(int textColor, int bgColor);

	void printChessBoardFromWhitePerspective(const Board& board);

	void printChessBoardFromBlackPerspective(const Board& board);

} 
