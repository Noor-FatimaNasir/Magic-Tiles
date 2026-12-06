#include "Menu.h"
#include "myconsole.h"
#include "mygraphics.h"
#include <cstdio>

static const COLORREF MENU_SKY_BG = RGB(135, 206, 250);

void drawSideTileStrips() {
    const int stripWidth = 55;
    const int blockHeight = 95;
    const int topY = 25;
    const int bottomY = 960;
    const int leftX = 35;
    const int rightX = 1480;

    COLORREF palette[4] = { STRIP_BLUE, STRIP_GREEN, STRIP_RED, STRIP_PINK };
    int colorIndex = 0;

    for (int y = topY; y + blockHeight <= bottomY; y += blockHeight + 8) {
        COLORREF col = palette[colorIndex % 4];
        myRect(leftX, y, leftX + stripWidth, y + blockHeight, MENU_BTN_BORDER, col);
        myRect(rightX, y, rightX + stripWidth, y + blockHeight, MENU_BTN_BORDER, col);
        colorIndex++;
    }
}

void drawMenuBanner() {
    myRect(MENU_BANNER_LEFT, MENU_BANNER_TOP, MENU_BANNER_RIGHT, MENU_BANNER_BOTTOM,
        MENU_BANNER_BORDER, MENU_BANNER_FILL);

    myLine(MENU_BANNER_LEFT + 20, MENU_BANNER_BOTTOM + 10,
        MENU_BANNER_RIGHT - 20, MENU_BANNER_BOTTOM + 10, MENU_BTN_BORDER);

    char titleText[] = "MAGIC TILES";
    myDrawTextWithFont(560, 62, 72, titleText, MENU_BANNER_BORDER, MENU_BANNER_FILL);

    myEllipse(260, 75, 290, 105, STRIP_BLUE, STRIP_BLUE);
    myEllipse(1265, 75, 1295, 105, STRIP_PINK, STRIP_PINK);
}

// Draws the menu background, banner, buttons, and selected option.
void drawMenuScreen(int selectedOption, int currentHighScore) {
    ClearScreen();
    myRect(0, 0, 1920, 1080, MENU_SKY_BG, MENU_SKY_BG);
    drawSideTileStrips();
    drawMenuBanner();

    char labels[MENU_TOTAL_OPTIONS][18] = {
        "PLAY",
        "BEST SCORE",
        "INSTRUCTIONS",
        "QUIT"
    };

    int textXOffsets[MENU_TOTAL_OPTIONS] = {
        735,
        695,
        655,
        735
    };

    for (int i = 0; i < MENU_TOTAL_OPTIONS; i++) {
        int btnTop = MENU_BTN_START_Y + i * MENU_BTN_GAP;
        int btnBottom = btnTop + MENU_BTN_HEIGHT;

        COLORREF borderColor = MENU_BTN_BORDER;
        COLORREF fillColor = MENU_BTN_FILL;

        if (i == selectedOption) {
            borderColor = MENU_BTN_ACTIVE_BORDER;
            fillColor = RGB(230, 245, 255);

            // Outer highlight frame for the active button
            myRect(MENU_BTN_LEFT - 5, btnTop - 5, MENU_BTN_RIGHT + 5, btnBottom + 5,
                borderColor, fillColor);

            // Small arrow marker on the left of the active button
            char arrowText[] = ">";
            myDrawTextWithFont(MENU_BTN_LEFT - 45, btnTop + 16, 40, arrowText,
                MENU_BTN_ACTIVE_BORDER, MENU_SKY_BG);
        }

        myRect(MENU_BTN_LEFT, btnTop, MENU_BTN_RIGHT, btnBottom, borderColor, fillColor);
        myDrawTextWithFont(textXOffsets[i], btnTop + 18, 38, labels[i],
            MENU_TEXT_DARK, fillColor);
    }

    char scoreLine[32];
    snprintf(scoreLine, sizeof(scoreLine), "BEST SCORE: %d", currentHighScore);
    myDrawTextWithFont(665, 555, 28, scoreLine, MENU_TEXT_DARK, MENU_SKY_BG);

    char hintLine1[] = "UP / DOWN : Move";
    myDrawTextWithFont(645, 595, 24, hintLine1, MENU_TEXT_DARK, MENU_SKY_BG);

    char hintLine2[] = "ENTER : Select";
    myDrawTextWithFont(655, 628, 24, hintLine2, MENU_TEXT_DARK, MENU_SKY_BG);
}

void showBestScoreScreen(int currentHighScore) 
{
    ClearScreen();
    myRect(0, 0, 1920, 1080, MENU_SKY_BG, MENU_SKY_BG);
    drawSideTileStrips();
    drawMenuBanner();

    myRect(470, 245, 1070, 470, MENU_BTN_ACTIVE_BORDER, MENU_BTN_FILL);

    char heading[] = "BEST SCORE";
    myDrawTextWithFont(675, 270, 44, heading, MENU_TEXT_DARK, MENU_BTN_FILL);

    char scoreBuf[20];
    snprintf(scoreBuf, sizeof(scoreBuf), "%d", currentHighScore);
    myDrawTextWithFont(735, 340, 64, scoreBuf, STRIP_BLUE, MENU_BTN_FILL);

    char backHint[] = "Press ENTER or ESC to return";
    myDrawTextWithFont(615, 510, 24, backHint, MENU_TEXT_DARK, MENU_SKY_BG);

    bool viewingBestScore = true;
    while (viewingBestScore) {
        int key = CheckKeyPressed(50);
        if (key == VK_RETURN || key == ESCKEY) {
            Sleep(120);
            FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
            viewingBestScore = false;
        }
    }
}

// Reads menu input and returns the option selected by the player.
int runStartMenu(int currentHighScore)
{
    int selected = MENU_PLAY;
    //Draw once when the menu first opens
    drawMenuScreen(selected, currentHighScore);
    int inMenu = 1;
    while (inMenu == 1)
    {
        int key = CheckKeyPressed(30);

        if (key == 0 && (GetAsyncKeyState(VK_RETURN) & 0x8000))
        {
            key = VK_RETURN;
            Sleep(150);
        }
        //  Redraw when selection moves UP
        if (key == UPKEY)
        {
            selected = (selected - 1 + MENU_TOTAL_OPTIONS) % MENU_TOTAL_OPTIONS;
            drawMenuScreen(selected, currentHighScore);
        }
        else if (key == DOWNKEY)
        {
            selected = (selected + 1) % MENU_TOTAL_OPTIONS;
            drawMenuScreen(selected, currentHighScore);
        }
        else if (key == VK_RETURN)
        {
            Sleep(120);
            if (selected == MENU_PLAY)
            {
                return MENU_PLAY;
            }
            else if (selected == MENU_BEST_SCORE)
            {
                return MENU_BEST_SCORE;
            }
            else if (selected == MENU_INSTRUCTIONS)
            {
                return MENU_INSTRUCTIONS;
            }
            else if (selected == MENU_QUIT)
            {
                return MENU_QUIT;
            }
        }
        else if (key == ESCKEY)
        {
            return MENU_QUIT;
        }
    }
    return MENU_QUIT;
}
      