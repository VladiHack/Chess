#include "Game.h"

Game::Game() {}

Game::~Game()
{
    for (size_t i = 0; i < history.getSize(); ++i) 
    {
        delete history[i];
    }
    history.clear();
}

void Game::addPosition(Position* position) 
{
    history.push_back(position);
}

bool Game::isThreefoldRepetition() const
{
    size_t count = 0;

    for (size_t i = 0; i < history.getSize(); ++i)
    {
        int repetitions = 0;
        for (size_t j = 0; j < history.getSize(); ++j) 
        {
            if (*history[i] == *history[j]) 
            {
                repetitions++;
            }
        }

        if (repetitions >= 3) 
        {
            return true;
        }
    }

    return false;
}

const MyVector<Position*>& Game::getHistory() const 
{
    return history;
}

bool Game::saveToFile(const std::string& filename) const 
{
    std::ofstream outFile(filename, std::ios::binary);
    if (!outFile) 
    {
        return false;
    }

    
    size_t count = history.getSize();
    outFile.write((const char*)(&count), sizeof(count));

    // Saving each position
    for (size_t i = 0; i < count; ++i) 
    {
        const Position& pos = *history[i];

        // Saving side to play color
        PieceColor color = pos.getSideToPlay();
        outFile.write((const char*)(&color), sizeof(color));

        // Saving board
        const Board& board = pos.getBoard();
        for (int row = 0; row < Constants::ROWS; ++row) 
        {
            for (int col = 0; col < Constants::COLS; ++col)
            {
                Piece* piece = board.getPieceAt(row, col);
                if (piece)
                {
                    // Saving that there is a piece
                    bool hasPiece = true;
                    outFile.write((const char*) (&hasPiece), sizeof(hasPiece));

                    // Saving type and color of the piece
                    PieceType type = piece->getType();
                    PieceColor color = piece->getColor();
                    outFile.write((const char*)(&type), sizeof(type));
                    outFile.write((const char*)(&color), sizeof(color));

                    // Saving hasMoved state
                    bool hasMoved = piece->getHasMoved();
                    outFile.write((const char*)(&hasMoved), sizeof(hasMoved));
                }
                else {
                    // Saving that there is no piece (nullptr)
                    bool hasPiece = false;
                    outFile.write((const char*) (&hasPiece), sizeof(hasPiece));
                }
            }
        }
    }

    return outFile.good();
}

bool Game::loadFromFile(const std::string& filename)
{
    std::ifstream inFile(filename, std::ios::binary);
    if (!inFile) 
    {
        return false;
    }

    // Cleaning the current history
    for (size_t i = 0; i < history.getSize(); ++i) 
    {
        delete history[i];
    }
    history.clear();

    // Reading number of positions
    size_t count;
    inFile.read((char*)(&count), sizeof(count));

    for (size_t i = 0; i < count; ++i)
    {
        Position* pos = new Position();

        // Reading color of side to play
        PieceColor color;
        inFile.read((char*)(&color), sizeof(color));
        pos->setSideToPlayColor(color);

        // Reading board
        Board& board = pos->getBoard();
        board.free(); //Cleaning current board

        for (int row = 0; row < Constants::ROWS; ++row) 
        {
            for (int col = 0; col < Constants::COLS; ++col) 
            {
                bool hasPiece;
                inFile.read((char*)(&hasPiece), sizeof(hasPiece));

                if (hasPiece)
                {
                    PieceType type;
                    PieceColor pieceColor;
                    bool hasMoved=false;

                    inFile.read((char*)(&type), sizeof(type));
                    inFile.read((char*)(&pieceColor), sizeof(pieceColor));
                    inFile.read((char*)(&hasMoved), sizeof(hasMoved));

                    // Creating new piece
                    Piece* piece = nullptr;
                    switch (type) 
                    {
                    case PieceType::Pawn: piece = new Pawn(pieceColor); break;
                    case PieceType::Rook: piece = new Rook(pieceColor); break;
                    case PieceType::Knight: piece = new Knight(pieceColor); break;
                    case PieceType::Bishop: piece = new Bishop(pieceColor); break;
                    case PieceType::Queen: piece = new Queen(pieceColor); break;
                    case PieceType::King: piece = new King(pieceColor); break;
                    }
                    piece->setHasMoved(hasMoved);
                    board.setPieceAt(row, col, piece);
                }
                else
                {
                    board.setPieceAt(row, col, nullptr);
                }

            }
        }


        history.push_back(pos);
    }

    return inFile.good();
}