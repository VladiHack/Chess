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
