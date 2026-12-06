#include<cstdio>
#include "TileGraphics.h"
#include "Game.h"
#include "mygraphics.h"
#include "myconsole.h"

// Draws the board, lane dividers, and hit-zone lines.
void drawColumns() {
    COLORREF lineCol = RGB(255, 255, 255);
    COLORREF backCol = RGB(20, 20, 20);

    myRect(leftSide, topEdge, leftSide + boxWidth, bottomEdge, lineCol, backCol);

    int lane = 1;
    while (lane < totalLanes) {
        int lineX = leftSide + (lane * laneWidth);
        myLine(lineX, topEdge, lineX, bottomEdge, lineCol);
        lane++;
    }

    COLORREF goldLine = RGB(255, 215, 0);
    myLine(leftSide, hitTop, leftSide + boxWidth, hitTop, goldLine);
    myLine(leftSide, hitBottom, leftSide + boxWidth, hitBottom, goldLine);
}

// Draws all active tiles on the board.
void drawTiles() {
    for (int i = 0; i < maxTiles; i++) {
        if (tiles[i].active == true && tiles[i].y < bottomEdge) {
            int startX = leftSide + (tiles[i].column * laneWidth) + ((laneWidth - tileW) / 2);
            int endX = startX + tileW;

            int startY = tiles[i].y;
            if (startY < topEdge) {
                startY = topEdge;
            }

            int endY = tiles[i].y + tileH;
            if (endY > bottomEdge) {
                endY = bottomEdge;
            }

            COLORREF fillCol = RGB(70, 138, 219);
            COLORREF borderCol = RGB(255, 255, 255);

            if (tiles[i].type == normalTile) {
                fillCol = RGB(200, 162, 255);
            }
            else if (tiles[i].type == blueTile) {
                fillCol = RGB(30, 120, 255);
            }
            else if (tiles[i].type == greenTile) {
                fillCol = RGB(40, 180, 90);
            }
            else if (tiles[i].type == redTile) {
                fillCol = RGB(220, 50, 60);
            }
            else if (tiles[i].type == pinkTile) {
                fillCol = RGB(255, 105, 180);
            }

            if (endY > startY) {
                myRect(startX, startY, endX, endY, borderCol, fillCol);

                // White diamond outline strictly on the rare pink bonus tiles
                if (tiles[i].type == pinkTile) {
                    int midX = (startX + endX) / 2;
                    int midY = (startY + endY) / 2;
                    if ((endY - startY) > 60) {
                        myLine(midX, midY - 22, midX + 22, midY, RGB(255, 255, 255));
                        myLine(midX + 22, midY, midX, midY + 22, RGB(255, 255, 255));
                        myLine(midX, midY + 22, midX - 22, midY, RGB(255, 255, 255));
                        myLine(midX - 22, midY, midX, midY - 22, RGB(255, 255, 255));
                    }
                }
            }
        }
    }
}

// Erases each tile previous position and moves it downward.
void moveTiles() {
    for (int i = 0; i < maxTiles; i++) {
        if (tiles[i].active == true) {
            int startX = leftSide + (tiles[i].column * laneWidth) + ((laneWidth - tileW) / 2);
            int endX = startX + tileW;

            int oldTop = tiles[i].y;
            if (oldTop < topEdge) {
                oldTop = topEdge;
            }

            int oldBottom = tiles[i].y + tileH;
            if (oldBottom > bottomEdge) {
                oldBottom = bottomEdge;
            }

            if (oldBottom > oldTop) {
                myRect(startX, oldTop, endX, oldBottom, RGB(20, 20, 20), RGB(20, 20, 20));
            }

            tiles[i].y = tiles[i].y + fallSpeed;

        }
    }

    COLORREF goldLine = RGB(255, 215, 0);
    myLine(leftSide, hitTop, leftSide + boxWidth, hitTop, goldLine);
    myLine(leftSide, hitBottom, leftSide + boxWidth, hitBottom, goldLine);
}

// Increases the tile speed as the game progresses.
void updateSpeed(int frames) {
    if (frames > 0) {
        if (frames % 200 == 0) {
            if (fallSpeed < 25) {
                fallSpeed = fallSpeed + 1;
            }
        }
    }
}
// Draws the current score and remaining lives.
void drawHUD(int currentScore, int currentLives) {
    COLORREF hudBg = RGB(240, 240, 240);
    COLORREF scoreCol = RGB(20, 20, 20);
    COLORREF livesCol = RGB(200, 30, 30);

    // Clear the top strip above topEdge so old score/lives text doesn't overlap
    myRect(leftSide, 0, leftSide + boxWidth, topEdge - 1, hudBg, hudBg);

    char scoreBuf[32];
    snprintf(scoreBuf, sizeof(scoreBuf), "SCORE: %d", currentScore);
    myDrawTextWithFont(leftSide + 10, 0, 18, scoreBuf, scoreCol, hudBg);

    char livesBuf[32];
    snprintf(livesBuf, sizeof(livesBuf), "LIVES: %d", currentLives);
    myDrawTextWithFont(leftSide + (laneWidth * 2) - 40, 0, 18, livesBuf, livesCol, hudBg);
}