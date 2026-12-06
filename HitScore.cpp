#include "HitScore.h"
#include "Game.h"

int getTilePoints(int type)
{
    if (type == normalTile)
        return 10;

    else if (type == blueTile)
        return 15;

    else if (type == pinkTile)
        return 20;

    else if (type == greenTile)
        return 30;

    else if (type == redTile)
        return -10;

    return 0;
}

void addTileScore(int type, int& score)
{
    score += getTilePoints(type);
}
