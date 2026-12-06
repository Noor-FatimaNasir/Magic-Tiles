#include"sound.h" 
#include<windows.h>


//this function plays a winning sound when the player surpasses a high score.
void playWinSound()
{
	Beep(523, 200);
	Beep(659, 200);
	Beep(784, 200);
	Beep(1047, 200);
}

//this function plays a losing sound when a tile is missed or wrong tile is choosed.
void  playLoseSound()
{
	Beep(400, 400);
	Beep(300, 400);
	Beep(200, 700);
}

//this function plays a sound when a tile is hit at the right time.
void tileHitSound()
{
	Beep(600, 80);
}