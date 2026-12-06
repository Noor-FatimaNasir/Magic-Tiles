#include "Score.h"

int getPoints(TileType type)
{
    if (type == NORMAL)
        return 10;

    else if (type == PINK)
        return 20;

    else if (type == GREEN)
        return 30;

    return 0;
}

void updateScore(TileType type, int& score)
{
    score = score + getPoints(type);
}

void updateLives(int& lives)
{
    if (lives > 0)
    {
        lives--;
    }
}