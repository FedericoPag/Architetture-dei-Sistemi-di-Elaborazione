#ifndef _MENU_H
#define _MENU_H
#endif

#include "../GLCD/GLCD.h"

typedef enum { 
	initial, numBoard, chooseOpposite, gameField 
} page;

typedef enum {
	b_none, single, two
} boards;

typedef enum {
	g_none, human, NPC
} gamer;


void drawMenuBoard(void);
void drawMenuOpposite(void);
void chooseSingle(void);
void chooseTwo(void);
void chooseHuman(void);
void chooseNPC(void);
