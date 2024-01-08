/*--------------File Info-------------------------------------------------------------------------------
** File name:				fieldCreator.h
** Descriptions:		This ADT needs to launch the function that creates graphic game
**------------------------------------------------------------------------------------------------------
** Created by:			F. Paglialunga
** Created date:		2023-12-20
** Version:				  1.0
** Descriptions:		The original version
**
**------------------------------------------------------------------------------------------------------
** Modified by:			
** Modified date:	
** Version:
** Descriptions:		
********************************************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include "../GLCD/GLCD.h"
#include "../timer/timer.h"

typedef enum {
	vertical, horizontal
} orientation;

typedef enum {
	d_down, d_left, d_right, d_up
} direction;

typedef struct {
 int r, c;
} coordinate;

typedef struct {
	coordinate c;
	orientation o;
} wall;

typedef struct {
	coordinate f;
	int walls;
	uint16_t pcolor;
} player;


int calcSquareRow(int r);
int calcSquareCol(int c);
void setCoundown(int value);
void setTitleColor(uint16_t color);
void setPrimaryColor(uint16_t color);
void setSecondaryColor(uint16_t color);
void setBackground(uint16_t color);
int isEqual(uint16_t color);
void launchField(void);
void startGame(void);
void changeTurn(void);
void setTimerActing(void);
void drawAvailable(void);
void getAvailableMoves(coordinate *available, player p);
void deleteAvaSquares(void);
void drawInitPage(void);
void INT0button_handler(void);
void INT1button_handler(void);
void INT2button_handler(void);
void drawWall(wall w);
void deleteWall (wall w);
int getPlaying(void);
void getAvaSquares(void);
void drawPlayingInfo(void);
void sendAlert(char *tmp, int init);
void movePlayer(direction dir);
void confirmMove(void);
void drawWinPage(int winner);
void checkWin(void);
int checkWall(void);
int euclideanDistance(coordinate a, coordinate b);
int checkFlooding(player p, int winVal);
int checkCrosses(int i);

/*********************************************************************************************************
      END FILE
*********************************************************************************************************/
