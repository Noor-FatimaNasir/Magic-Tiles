#ifndef GAMEPLAY_H
#define GAMEPLAY_H

#include"mygraphics.h"
#include"myconsole.h"
#include"Game.h"
#include"sound.h"
#include"HitScore.h"
#include"TileGraphics.h"

extern int score;
extern int lives;
extern int highScore;
extern bool WinningSound;
extern bool gameOver;

bool checkHit(int column);
void checkMissedTiles();
void handleInput(int key);
void drawPauseBox();
void runPauseState();
// Returns whether the game has ended.
bool isGameOver()
{
    return gameOver;
}



// Reduce one life
// Removes one life and ends the game if no lives remain.
void loseLife()
{
    if (lives > 0)
    {
        lives--;
        playLoseSound();
    }

    if (lives <= 0)
    {
        gameOver = true;
    }
}

// Check correct and wrong key presses

// Checks for a tile in the selected lane and applies the hit result.
bool checkHit(int column) {
    if (column < 0 || column >= totalLanes) {
        return false;
    }

    for (int i = 0; i < maxTiles;i++)
    {
        if (tiles[i].active && tiles[i].column == column)
        {
            int tileTop = tiles[i].y;
            int tileBottom = tiles[i].y + tileH;

            if (tileBottom >= hitTop && tileTop <= hitBottom)
            {
                addTileScore(tiles[i].type, score);
                if (score < 0)
                {
                    score = 0;
                }
                if (tiles[i].type == redTile)
                {
                    loseLife();
                }
                else
                {
                    tileHitSound();
                }
                tiles[i].active = false;

                int startX = leftSide + (tiles[i].column * laneWidth) + ((laneWidth - tileW) / 2);
                int endX = startX + tileW;

                int clearTop = tiles[i].y;
                if (clearTop < topEdge)
                {
                    clearTop = topEdge;
                }

                int clearBottom = tiles[i].y + tileH;
                if (clearBottom > bottomEdge)
                {
                    clearBottom = bottomEdge;
                }

                if (clearBottom > clearTop)
                {
                    myRect(startX, clearTop, endX, clearBottom, RGB(20, 20, 20), RGB(20, 20, 20));
                }

                return true;

            }
        }
    }
    //Wrong key
    loseLife();
    return false;
}
//Detect missed tiles
// Checks for tiles that passed the bottom of the board without being hit.
void checkMissedTiles()
{
    for (int i = 0; i < maxTiles; i++)
    {
        if (tiles[i].active && tiles[i].y > bottomEdge)
        {
            tiles[i].active = false;
            if (tiles[i].type != redTile)
            {
                loseLife();
            }
        }
    }
}
// Graphic pause box drawn over the game board
// Draws the pause menu over the game board.
void drawPauseBox()
{
    int boxLeft = leftSide + 240;
    int boxTop = 220;
    int boxRight = leftSide + boxWidth - 240;
    int boxBottom = 460;

    COLORREF panelFill = RGB(15, 23, 66);
    COLORREF goldBorder = RGB(255, 215, 0);
    COLORREF cyanBorder = RGB(0, 170, 255);
    COLORREF whiteText = RGB(255, 255, 255);

    myRect(boxLeft, boxTop, boxRight, boxBottom, goldBorder, panelFill);
    myRect(boxLeft + 12, boxTop + 12, boxRight - 12, boxBottom - 12, cyanBorder, panelFill);

    char pauseTitle[] = "GAME PAUSED";
    myDrawTextWithFont(boxLeft + 150, boxTop + 45, 44, pauseTitle, goldBorder, panelFill);

    char resumeText[] = "Press P to Resume";
    myDrawTextWithFont(boxLeft + 135, boxTop + 115, 28, resumeText, whiteText, panelFill);

    char endText[] = "Press ESC to Quit";
    myDrawTextWithFont(boxLeft + 145, boxTop + 155, 24, endText, whiteText, panelFill);
}

// Keeps the game paused until P (resume) or ESC (end game) is pressed
// Pauses the game until the player resumes or exits.
void runPauseState()
{
    drawPauseBox();

    bool paused = true;
    while (paused)
    {
        int pKey = CheckKeyPressed(50);
        if (pKey == 'P' || pKey == 'p')
        {
            Sleep(120);
            ClearScreen();
            drawColumns();
            drawTiles();
            drawHUD(score, lives);
            FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
            paused = false;
        }
        else if (pKey == ESCKEY)
        {
            gameOver = true;
            paused = false;
        }
    }
}

// Processes the player key press during gameplay.
void handleInput(int key)
{
    if (score > highScore)
    {
        highScore = score;
        if (!WinningSound)
        {
            WinningSound = true;
            playWinSound();
        }
    }

    if (key == 'A' || key == VK_NUMPAD1) {
        checkHit(0);
    }
    else if (key == 'S' || key == VK_NUMPAD2) {
        checkHit(1);
    }
    else if (key == 'D' || key == VK_NUMPAD3) {
        checkHit(2);
    }
    else if (key == 'F' || key == VK_NUMPAD4) {
        checkHit(3);
    }
}

#endif


