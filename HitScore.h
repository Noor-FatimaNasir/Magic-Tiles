#ifndef HITSCORE_H
#define HITSCORE_H

// Returns the value in from of points for a specific  tile type.
int getTilePoints(int type);

// Adds the selected tile's points to the current score.
void addTileScore(int type, int& score);


#endif
