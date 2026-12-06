#ifndef SCORE_H
#define SCORE_H

enum TileType
{
    NORMAL,
    PINK,
    GREEN
};

// Returns the points assigned to a tile type.
int getPoints(TileType type);

// Adds the tile's points to the score.
void updateScore(TileType type, int& score);

// Removes one life if the player has any remaining.
void updateLives(int& lives);

#endif
