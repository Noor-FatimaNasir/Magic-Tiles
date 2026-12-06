#ifndef MENU_H
#define MENU_H

#include <windows.h>

// Menu option indices
const int MENU_PLAY = 0;
const int MENU_BEST_SCORE = 1;
const int MENU_INSTRUCTIONS = 2;
const int MENU_QUIT = 3;
const int MENU_TOTAL_OPTIONS = 4;

// Layout coordinates for the maximized console window
const int MENU_BANNER_LEFT = 220;
const int MENU_BANNER_TOP = 35;
const int MENU_BANNER_RIGHT = 1320;
const int MENU_BANNER_BOTTOM = 150;

const int MENU_BTN_LEFT = 570;
const int MENU_BTN_WIDTH = 400;
const int MENU_BTN_RIGHT = MENU_BTN_LEFT + MENU_BTN_WIDTH;
const int MENU_BTN_HEIGHT = 64;
const int MENU_BTN_START_Y = 185;
const int MENU_BTN_GAP = 86;

// Colors (matching light F0 console background + tile palette)
const COLORREF MENU_BG_COLOR = RGB(242, 242, 238);
const COLORREF MENU_BANNER_FILL = RGB(15, 23, 66);
const COLORREF MENU_BANNER_BORDER = RGB(255, 215, 0);

const COLORREF MENU_BTN_FILL = RGB(255, 255, 255);
const COLORREF MENU_BTN_BORDER = RGB(40, 45, 65);
const COLORREF MENU_BTN_ACTIVE_BORDER = RGB(0, 170, 255);
const COLORREF MENU_TEXT_DARK = RGB(20, 25, 45);
const COLORREF MENU_TEXT_LIGHT = RGB(255, 255, 255);

const COLORREF STRIP_BLUE = RGB(30, 120, 255);
const COLORREF STRIP_GREEN = RGB(30, 195, 95);
const COLORREF STRIP_RED = RGB(235, 55, 65);
const COLORREF STRIP_PINK = RGB(245, 110, 175);

// Draws the title banner at the top of a menu.
void drawMenuBanner();
// Draws the decorative tile strips along the sides of a menu.
void drawSideTileStrips();
// Draws the start menu and highlights the selected option.
void drawMenuScreen(int selectedOption, int currentHighScore);
// Displays the best score screen.
void showBestScoreScreen(int currentHighScore);
// Lets the player choose an option from the start menu.
int runStartMenu(int currentHighScore);

#endif

