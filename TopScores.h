#ifndef TOPSCORES_H
#define TOPSCORES_H

#include <fstream>
#include <cstdio>
#include <windows.h>
#include "mygraphics.h"
#include "myconsole.h"
#include "Menu.h"

const int TOP_SCORE_COUNT = 3;
const int MAX_SAVED_SCORES = 100;
const char TOP_SCORE_FILE[] = "highscores.txt";
const char ALL_SCORES_FILE[] = "all_scores.txt";

// Loads the saved top scores from the score file.
inline void loadTopScores(int topScores[TOP_SCORE_COUNT])
{
    for (int i = 0; i < TOP_SCORE_COUNT; i++)
    {
        topScores[i] = 0;
    }

    std::ifstream inFile(TOP_SCORE_FILE);
    if (inFile.is_open())
    {
        int idx = 0;
        int val = 0;
        while (idx < TOP_SCORE_COUNT && (inFile >> val))
        {
            if (val > 0)
            {
                topScores[idx] = val;
            }
            idx++;
        }
        inFile.close();
    }
}

// Saves the top scores to the score file.
inline void saveTopScores(const int topScores[TOP_SCORE_COUNT])
{
    std::ofstream outFile(TOP_SCORE_FILE);
    if (outFile.is_open())
    {
        for (int i = 0; i < TOP_SCORE_COUNT; i++)
        {
            outFile << topScores[i] << "\n";
        }
        outFile.close();
    }
}

// Updates Top 3 only when newScore beats one of the top three, then saves to disk.
inline void recordScoreIfTopThree(int newScore, int topScores[TOP_SCORE_COUNT])
{
    if (newScore > topScores[TOP_SCORE_COUNT - 1])
    {
        int pos = -1;
        for (int i = 0; i < TOP_SCORE_COUNT; i++)
        {
            if (pos == -1 && newScore > topScores[i])
            {
                pos = i;
            }
        }

        if (pos != -1)
        {
            for (int i = TOP_SCORE_COUNT - 1; i > pos; i--)
            {
                topScores[i] = topScores[i - 1];
            }
            topScores[pos] = newScore;
            saveTopScores(topScores);
        }
    }
}

// Appends a finished game score to the all-scores file.
inline void appendSavedScore(int newScore)
{
    std::ofstream outFile(ALL_SCORES_FILE, std::ios::app);
    if (outFile.is_open())
    {
        outFile << newScore << "\n";
        outFile.close();
    }
}

// Loads saved scores from disk; returns how many were read.
inline int loadAllSavedScores(int savedScores[MAX_SAVED_SCORES])
{
    int count = 0;
    std::ifstream inFile(ALL_SCORES_FILE);
    if (inFile.is_open())
    {
        int val = 0;
        while (count < MAX_SAVED_SCORES && (inFile >> val))
        {
            savedScores[count] = val;
            count++;
        }
        inFile.close();
    }
    return count;
}

// Displays Top 1 = Gold, Top 2 = Silver, Top 3 = Bronze,
// and other saved scores (excluding duplicates of Top 3) = normal text color.
inline void runBestScoreMenu(const int topScores[TOP_SCORE_COUNT])
{
    int savedScores[MAX_SAVED_SCORES];
    int totalSaved = loadAllSavedScores(savedScores);

    COLORREF skyBg = RGB(135, 206, 250);
    COLORREF cardBg = MENU_BTN_FILL;
    COLORREF borderCol = MENU_BTN_ACTIVE_BORDER;

    COLORREF goldCol = RGB(210, 155, 10);
    COLORREF silverCol = RGB(120, 130, 145);
    COLORREF bronzeCol = RGB(175, 95, 35);
    COLORREF normalCol = MENU_TEXT_DARK;

    ClearScreen();
    myRect(0, 0, 1920, 1080, skyBg, skyBg);
    drawSideTileStrips();
    drawMenuBanner();

    myRect(360, 185, 1180, 745, borderCol, cardBg);

    char titleText[] = "BEST SCORES";
    myDrawTextWithFont(615, 202, 40, titleText, MENU_TEXT_DARK, cardBg);

    int currentY = 265;
    int stepY = 34;

    if (topScores[0] > 0)
    {
        char top1Buf[32];
        snprintf(top1Buf, sizeof(top1Buf), "%d", topScores[0]);
        myDrawTextWithFont(690, currentY, 30, top1Buf, goldCol, cardBg);
        currentY += stepY;
    }

    if (topScores[1] > 0)
    {
        char top2Buf[32];
        snprintf(top2Buf, sizeof(top2Buf), "%d", topScores[1]);
        myDrawTextWithFont(690, currentY, 30, top2Buf, silverCol, cardBg);
        currentY += stepY;
    }

    if (topScores[2] > 0)
    {
        char top3Buf[32];
        snprintf(top3Buf, sizeof(top3Buf), "%d", topScores[2]);
        myDrawTextWithFont(690, currentY, 30, top3Buf, bronzeCol, cardBg);
        currentY += stepY;
    }

    currentY += 12;

    int shownNormal = 0;
    int maxNormal = 10;
    int idx = totalSaved - 1;

    while (idx >= 0 && shownNormal < maxNormal)
    {
        int val = savedScores[idx];
        bool isTopScore = (val == topScores[0] || val == topScores[1] || val == topScores[2]);

        if (!isTopScore)
        {
            char normBuf[32];
            snprintf(normBuf, sizeof(normBuf), "%d", val);
            myDrawTextWithFont(690, currentY, 24, normBuf, normalCol, cardBg);
            currentY += 28;
            shownNormal++;
        }

        idx--;
    }

    if (topScores[0] == 0 && topScores[1] == 0 && topScores[2] == 0 && shownNormal == 0)
    {
        char emptyMsg[] = "No saved scores yet.";
        myDrawTextWithFont(620, 320, 24, emptyMsg, normalCol, cardBg);
    }

    char backHint[] = "PRESS [ESC] OR [B] TO GO BACK";
    myDrawTextWithFont(560, 705, 20, backHint, MENU_TEXT_DARK, cardBg);

    FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
    bool viewing = true;
    while (viewing)
    {
        int k = CheckKeyPressed(30);
        if (k == ESCKEY || k == 'B' || k == 'b')
        {
            viewing = false;
        }
    }
    FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
}

// Displays the game instructions inside the sky-blue menu theme.
inline void runInstructionsMenu()
{
    COLORREF skyBg = RGB(135, 206, 250);
    COLORREF cardBg = MENU_BTN_FILL;
    COLORREF borderCol = MENU_BTN_ACTIVE_BORDER;
    COLORREF textCol = MENU_TEXT_DARK;

    const char* instructions[] = {
        "WELCOME TO MAGIC TILES Brought to you by Freshies!",
        "1. A,S,D,F keys controls the corresponding tile.",
        "2. Entire game is controlled through keyboard keys (No use of cursor).",
        "3. Pressing P during game pauses the game.",
        "4. Escape key is used to exit from the current console to the previous one or to end the game.",
        "5. Normal tile = 10 points",
        "     Blue Tile = 15 points",
        "     Pink tile = 20 points",
        "     Green tile = 30 points",
        "     Red tile = -10 points",
        "6. Pressing the Red tile by mistake loses 10 points and one life as well.",
        "7. Pressing any wrong tile results in the lose of one life.",
        "8. There are 3 lives in total and after the lives end the game end as well."
    };
    const int instructionCount = sizeof(instructions) / sizeof(instructions[0]);

    ClearScreen();
    myRect(0, 0, 1920, 1080, skyBg, skyBg);
    drawSideTileStrips();
    drawMenuBanner();

    myRect(260, 165, 1280, 780, borderCol, cardBg);

    char titleText[] = "INSTRUCTIONS";
    myDrawTextWithFont(600, 176, 38, titleText, textCol, cardBg);

    int currentY = 224;
    int stepY = 38;

    for (int i = 0; i < instructionCount; i++)
    {
        char lineBuf[200];
        snprintf(lineBuf, sizeof(lineBuf), "%s", instructions[i]);
        myDrawTextWithFont(285, currentY, 22, lineBuf, textCol, cardBg);
        currentY += stepY;
    }

    char backHint[] = "PRESS [ESC] OR [B] TO GO BACK";
    myDrawTextWithFont(560, 740, 22, backHint, textCol, cardBg);

    FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
    bool viewing = true;
    while (viewing)
    {
        int k = CheckKeyPressed(30);
        if (k == ESCKEY || k == 'B' || k == 'b')
        {
            viewing = false;
        }
    }
    FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
}

#endif