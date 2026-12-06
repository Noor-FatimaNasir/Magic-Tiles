#include<iostream>
#include<climits>
#include<iomanip>
#include<windows.h>
#include<cstdlib>
#include<ctime>
#include<cstdio>
#include"myconsole.h"
#include"mygraphics.h"
#include"Game.h"
#include"GamePlay.h"
#include"sound.h"
#include"Menu.h"
#include"TileGraphics.h"
#include"HitScore.h"
#include"Score.h"
#include"TopScores.h"
using namespace std;

Tile tiles[maxTiles];
int fallSpeed = 10;
int score = 0;
int lives = 3;
int highScore = 0;
int topScores[TOP_SCORE_COUNT] = { 0, 0, 0 };
bool WinningSound = false;
bool gameOver = false;

// Starts the game and manages menus, gameplay, scoring, and replay.
int main() {
    srand((unsigned int)time(0));

    ShowWindow(GetConsoleWindow(), SW_MAXIMIZE);
    Sleep(100);
    system("color F0");
    loadTopScores(topScores);
    highScore = topScores[0];

    int playAgain = 1;
    while (playAgain == 1)
    {
        FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
        int choice = runStartMenu(highScore);
        FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));

        if (choice == MENU_BEST_SCORE)
        {
            runBestScoreMenu(topScores);
        }
        else if (choice == MENU_INSTRUCTIONS)
        {
            runInstructionsMenu();
        }
        else if (choice == MENU_QUIT)
        {
            playAgain = 0;
        }
        else
        {
            score = 0;
            lives = 3;
            gameOver = false;
            WinningSound = false;
            fallSpeed = 10;

            for (int i = 0; i < maxTiles; i++)
            {
                tiles[i].active = false;
            }

            ClearScreen();
            drawColumns();
            drawHUD(score, lives);

            int frames = 0;
            while (!isGameOver())
            {
                int key = CheckKeyPressed(10);
                if (key == ESCKEY)
                {
                    gameOver = true;
                }
                else if (key == 'P' || key == 'p')
                {
                    runPauseState();
                }
                int activeCount = 0;
                for (int i = 0; i < maxTiles; i++)
                {
                    if (tiles[i].active == true)
                    {
                        activeCount++;
                    }
                }

                if (activeCount == 0) {
                    int howMany = (rand() % 2) + 1;
                    int firstCol = rand() % 4;
                    int slot0 = 0;

                    int chance1 = rand() % 10;
                    int chosenType1 = normalTile;
                    if (chance1 == 0)
                    {
                        chosenType1 = pinkTile;
                    }
                    else if (chance1 == 1)
                    {
                        chosenType1 = blueTile;
                    }
                    else if (chance1 == 2)
                    {
                        chosenType1 = greenTile;
                    }
                    else if (chance1 == 3)
                    {
                        chosenType1 = redTile;
                    }
                    else
                    {
                        chosenType1 = normalTile;
                    }

                    tiles[slot0].column = firstCol;
                    tiles[slot0].y = topEdge;
                    tiles[slot0].type = chosenType1;
                    tiles[slot0].active = true;

                    if (howMany == 2)
                    {
                        int secondCol = rand() % 4;
                        while (secondCol == firstCol)
                        {
                            secondCol = rand() % 4;
                        }
                        int slot1 = 1;

                        int chance2 = rand() % 10;
                        int chosenType2 = normalTile;
                        if (chance2 == 0)
                        {
                            chosenType2 = pinkTile;
                        }
                        else if (chance2 == 1 || chance2 == 2)
                        {
                            chosenType2 = blueTile;
                        }
                        else if (chance2 == 3 || chance2 == 5)
                        {
                            chosenType2 = greenTile;
                        }
                        else if (chance2 == 4)
                        {
                            chosenType2 = redTile;
                        }
                        else
                        {
                            chosenType2 = normalTile;
                        }

                        tiles[slot1].column = secondCol;
                        tiles[slot1].y = topEdge;
                        tiles[slot1].type = chosenType2;
                        tiles[slot1].active = true;
                    }
                }

                checkMissedTiles();
                moveTiles();
                drawColumns();
                drawTiles();
                updateSpeed(frames);
                handleInput(key);
                drawHUD(score, lives);

                frames++;
                Sleep(30);
            }

            appendSavedScore(score);
            recordScoreIfTopThree(score, topScores);
            highScore = topScores[0];

            ClearScreen();
            myRect(0, 0, 1920, 1080, RGB(242, 242, 238), RGB(242, 242, 238));
            myRect(340, 180, 1180, 620, RGB(15, 23, 66), RGB(255, 255, 255));

            char gameOverTitle[] = "GAME OVER";
            myDrawTextWithFont(560, 215, 56, gameOverTitle, RGB(220, 30, 45), RGB(255, 255, 255));

            char finalScore[50];
            snprintf(finalScore, sizeof(finalScore), "YOUR SCORE: %d", score);
            myDrawTextWithFont(535, 300, 34, finalScore, RGB(20, 25, 45), RGB(255, 255, 255));

            char bestScoreLine[50];
            snprintf(bestScoreLine, sizeof(bestScoreLine), "BEST SCORE: %d", highScore);
            myDrawTextWithFont(545, 345, 30, bestScoreLine, RGB(30, 120, 255), RGB(255, 255, 255));

            // Graphic Play Again box
            myRect(480, 415, 1040, 480, RGB(0, 170, 255), RGB(230, 245, 255));
            char replayOption[] = "PRESS [R] OR [ENTER] TO PLAY AGAIN";
            myDrawTextWithFont(515, 433, 26, replayOption, RGB(15, 23, 66), RGB(230, 245, 255));

            // Graphic Exit box
            myRect(480, 500, 1040, 560, RGB(40, 45, 65), RGB(245, 245, 245));
            char exitOption[] = "PRESS [ESC] TO QUIT";
            myDrawTextWithFont(615, 516, 26, exitOption, RGB(40, 45, 65), RGB(245, 245, 245));

            bool waitingForChoice = true;
            while (waitingForChoice)
            {
                int endKey = CheckKeyPressed(30);
                if (endKey == 'R' || endKey == 'r' || endKey == VK_RETURN)
                {
                    playAgain = 1;
                    waitingForChoice = false;
                    Sleep(150);
                    FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
                }
                else if (endKey == ESCKEY)
                {
                    playAgain = 0;
                    waitingForChoice = false;
                }
            }
        }
    }

    return 0;
}
