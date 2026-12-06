#ifndef TILEGRAPHICS_H
#define TILEGRAPHICS_H

// Declares the function that draws the board and its lane lines.
void drawColumns();
// Declares the function that draws active tiles.
void drawTiles();
// Declares the function that erases and moves tiles.
void moveTiles();
// Declares the function that increases tile speed over time.
void updateSpeed(int frames);
// Declares the function that draws the score and lives display.
void drawHUD(int currentScore, int currentLives);


#endif
