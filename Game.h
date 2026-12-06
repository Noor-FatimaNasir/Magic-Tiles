#ifndef GAME_H
#define GAME_H

const int leftSide = 50;
const int topEdge = 20;
const int laneWidth = 300;
const int totalLanes = 4;
const int boxWidth = laneWidth * totalLanes;
const int boxHeight = 760;
const int bottomEdge = topEdge + boxHeight;


//width of a single tile.
const int tileW = 300;
//height of the tile.
const int tileH = 475;

//the lines between which the user must click the tile.
const int hitTop = 580;      //upper line
const int hitBottom = 740;   //lower line


// it tells that which colour tile appears on the console.
const int normalTile = 0;
const int blueTile = 1;
const int greenTile = 2;
const int redTile = 3;
const int pinkTile = 4;


//maxium number of tiles that can come in one game play.
const int maxTiles = 100;
//Stores a tile's lane, vertical position, type, and active state.
struct Tile {
    int column;
    int y;
    int type;
    bool active;
};

extern Tile tiles[maxTiles];
extern int fallSpeed;

#endif
