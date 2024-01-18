/*--------------File Info-------------------------------------------------------------------------------
** File name:				fieldCreator.c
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

#include "game.h"
					 
#define DEBUG_MODE

/* graphic constants */
const uint16_t x0 = 6;
const uint16_t y0 = 25;										
const int l_square = 28;	
/* color variables */
uint16_t titleColor=Red;
uint16_t color1=Black;
uint16_t color2=White;
uint16_t colorBg=White;
/* status variables */
volatile int countdown=20;						// Count-down before changing turn
volatile int turn=0;									// Indicates which player is playing
volatile int mode;										// Indicates if move or insert wall
volatile int playing=0;								// Indicates if game is started
volatile int alert=0;									// Indicates if there is an alert message on screen
volatile int done;										// Indicates if perform something and what
volatile uint32_t history;						// Contains integer history as required
extern page status;										// status page
extern boards boardChoise;
extern gamer gamerChoise;
int received, sent;
volatile int myPlayerID;
/* Temporary variables */
player px;														// player tmp
wall tmp;															// wall tmp
volatile int n_walls;									// number of total walls inserted
coordinate available[8];							// contains available moves
volatile int k=0;											// number of available moves
volatile int n_moves=0;
/* gaming variables */
player pg[2];													
wall listOfWalls[16];


int calcSquareRow(int r) {
	return x0+r*(5+l_square);
}

int calcSquareCol(int c) {
	return y0+c*(5+l_square);
}

void setCoundown (int value) {
	countdown = value;
}

void setTitleColor (uint16_t color) {
	titleColor = color;
}

void setPrimaryColor (uint16_t color) {
	color1 = color;
}

void setSecondaryColor (uint16_t color) {
	color2= color;
}

void setBackground (uint16_t color) {
	colorBg = color;
}

int isEqual (uint16_t color) {
	return (color == colorBg);
}

void launchField(void) {
	LCD_Clear(colorBg);
	
	GUI_Text(80, 6, (uint8_t *) " Quoridor ", titleColor, colorBg);
	createField(x0, y0, 7, l_square, color1, color2);
	
}

void startGame(void) {	
	status = gameField;
	launchField();
	
	// Player 1
	pg[0].f.r = 0;
	pg[0].f.c = 3;
	pg[0].pcolor = Blue;
	pg[0].walls = 8;
	if (boardChoise == two && myPlayerID == 0 && gamerChoise == NPC) 
		pg[0].choise = NPC;	
	else pg[0].choise = human;
	LCD_DrawSquare(calcSquareRow(pg[0].f.c), calcSquareCol(pg[0].f.r), l_square, l_square, pg[0].pcolor, pg[0].pcolor);
	// Player 2
	pg[1].f.r = 6;
	pg[1].f.c = 3;
	pg[1].pcolor = Red;
	pg[1].walls = 8;
	if (boardChoise == two && myPlayerID == 1 && gamerChoise == NPC) 
		pg[1].choise = NPC;
	else if (boardChoise == single && gamerChoise == NPC)
			pg[1].choise = NPC;
	else pg[1].choise = human;
	LCD_DrawSquare(calcSquareRow(pg[1].f.c), calcSquareCol(pg[1].f.r), l_square, l_square, pg[1].pcolor, pg[1].pcolor);
		
	/* Menu:
	** turn = 0 -> Player 1's turn
	** turn = 1 -> Player 2's turn
	*/
	turn = 0;
	n_walls = 0;
	if (boardChoise == single) getAvaSquares();
	else if (myPlayerID == turn && gamerChoise == human) getAvaSquares();
	drawPlayingInfo();
	done = 0;
	alert = 0;
	n_walls = 0;
	n_moves = 0;
 	mode = 0;
	setCoundown(20);
	tmp.c.r = 0;
	tmp.c.c = 0;
	playing = 1;
	
	// Count-Down
	init_timer(0, 0.08 * 25000000);    // It has to be changed to 1*25000000
	if (boardChoise==single || (boardChoise==two && turn==myPlayerID))
		enable_timer(0);
}
	
void changeTurn (void) {
	if (!playing) {
		disable_timer(0);
		return;
	}
	
	if (turn == 0) turn = 1;
	else turn = 0;
	
	countdown = 20;
	mode = 0;
	done = 0;
	tmp.c.r = 0;
	tmp.c.c = 0;
	#ifndef DEBUG_MODE
	if (pg[turn].choise == human) sendAlert("Changing turn", (240-8*12)/2);
	#endif
	
	if (boardChoise == two && myPlayerID == turn)
		enable_timer(0);	
	else if (boardChoise == two && myPlayerID != turn) {
		disable_timer(0);
		reset_timer(0);
	}
	if (pg[turn].choise == human)getAvaSquares();
	else if (pg[turn].choise == NPC) moveNPC();
}

void setTimerActing(void) {
	char str[3];
	
	if (!alert) {
		LCD_DrawSquare(97, 265, 46, 46, pg[turn].pcolor, colorBg);
		sprintf(str, "%2d", countdown);
		GUI_Text(110, 282, (uint8_t *) "    ", color1, color2);
		if (countdown>=10) GUI_Text(113, 282, (uint8_t *) str, color1, color2);
		else GUI_Text(110, 282, (uint8_t *) str, color1, color2);
	}
	countdown--;
	if (countdown == -1) {
		history = turn << 24;	 
		history += 1 << 16;
		history += pg[turn].f.c << 8;
		history += pg[turn].f.r;
		deleteWall(tmp);
		deleteAvaSquares();
		changeTurn();
		if (boardChoise == two) sendMsg();
	}
}

void drawAvailable(void) {
	int i;
	for (i=0; i<k; i++)
		LCD_DrawSquare(calcSquareRow(available[i].c), calcSquareCol(available[i].r), l_square, l_square, Yellow, Yellow2);
}

int checkGoinCrashOnWall(int i, int j, int a, int b, player p, int flag) {
	int v;
	
	for (v=0; v<n_walls; v++) {
						switch (listOfWalls[v].o) {
							case horizontal:
								if (i>p.f.r) {
									if ((b==listOfWalls[v].c.c && a==listOfWalls[v].c.r) || (b==listOfWalls[v].c.c-1 && a==listOfWalls[v].c.r))
										flag = 1;
								}
								else if (i<p.f.r) {
									if ((b==listOfWalls[v].c.c && a==listOfWalls[v].c.r-1) || (b==listOfWalls[v].c.c-1 && a==listOfWalls[v].c.r-1))
										flag = 1;
								}
								break;
							case vertical:
								if (j>p.f.c) {
									if ((b==listOfWalls[v].c.c && a==listOfWalls[v].c.r) || (b==listOfWalls[v].c.c && a==listOfWalls[v].c.r-1))
										flag = 1;
								}
								else if (j<p.f.c) {
									if ((b==listOfWalls[v].c.c-1 && a==listOfWalls[v].c.r) || (b==listOfWalls[v].c.c-1 && a==listOfWalls[v].c.r-1))
										flag = 1;
								}
								break;
							default:
								break;
						}
					}
	
	return flag;
}

void getAvailableMoves(coordinate *available, player p) {
	int i, j, flag;
	player p_tmp;
	k = 0;
	
	for (i=p.f.r-1; i<7 && i<=p.f.r+1; i++) {
		for (j=p.f.c-1; j<7 && j<=p.f.c+1; j++) {
			flag = 0;
			if (i != p.f.r || j != p.f.c) {
				if (i != -1 && j != -1 && (i==p.f.r || j==p.f.c)) {
					if ((pg[0].f.r==i && pg[0].f.c==j && turn==1) || (pg[1].f.r==i && pg[1].f.c==j && turn==0)) {
						flag = 2;
					}
					flag = checkGoinCrashOnWall(i, j, i, j, p, flag);
					
					if (flag == 1) continue;

					if (flag == 0) {
						available[k].r = i;
						available[k].c = j;
						k++;
					}
					else if (flag == 2) {
						if (i<p.f.r && i>0) {
							available[k].r = i-1;
							available[k].c = j;
						}
						else if (i>p.f.r && i<6) {
							available[k].r = i+1;
							available[k].c = j;
						}
						else if (j<p.f.c && j>0) {
							available[k].r = i;
							available[k].c = j-1;
						}
						else if (j>p.f.c && j<6) {
							available[k].r = i;
							available[k].c = j+1;
						}
						else flag = 1;
						
						flag = checkGoinCrashOnWall(i, j, available[k].r, available[k].c, p, flag);
						if (flag == 2) k++;
					}
					
  					if (flag == 1) {
						flag = 2;
						p_tmp.f.r = i;
						p_tmp.f.c = j;
						if (i!=p.f.r) {
							if (j>0) {
								available[k].r = i;
								available[k].c = j-1;
								flag = checkGoinCrashOnWall(i, j-1, available[k].r, available[k].c, p_tmp, flag);
								if (flag == 2) k++;
							}
							if (j<6) {
								available[k].r = i;
								available[k].c = j+1;
								flag = checkGoinCrashOnWall(i, j+1, available[k].r, available[k].c, p_tmp, flag);
								if (flag == 2) k++;
							} 
						}
						else if (j!=p.f.c) {
							if (i>0) {
								available[k].r = i-1;
								available[k].c = j;
								flag = checkGoinCrashOnWall(i-1, j, available[k].r, available[k].c, p_tmp, flag);
								if (flag == 2) k++;
							}
							if (i<6) {
								available[k].r = i+1;
								available[k].c = j;
								flag = checkGoinCrashOnWall(i+1, j, available[k].r, available[k].c, p_tmp, flag);
								if (flag == 2) k++;
							}
						}
					}
				}
			}
		}
	}
	
	return;
}

void deleteAvaSquares(void) {
	int i;
	for(i=0; i<k; i++) {
			LCD_DrawSquare(calcSquareRow(available[i].c), calcSquareCol(available[i].r), l_square, l_square, color1, color2);
	}
}

void drawInitPage(void) {
	myPlayerID = -1;
	status = initial;
	sent = 0;
	received = 0;
	LCD_Clear(colorBg);
	
	GUI_Text(80, 40, (uint8_t *) " Quoridor ", titleColor, colorBg);
	LCD_DrawSquare(90, 60, 20, 20, Blue, Blue);
	LCD_DrawSquare(127, 60, 20, 20, Red, Red);
	
	LCD_DrawSquare(26, 228, 20, 188, Blue, colorBg);
	GUI_Text(30, 230, (uint8_t *) "Press INT0 key to start", Blue, colorBg);
}

void INT0button_handler(void) {
	disable_timer(0);
	reset_timer(0);
	playing = 0;
	myPlayerID = -1;
	received = 0;
	sent = 0;
	status = numBoard;
	gamerChoise = g_none;
	drawMenuBoard();
}

void INT1button_handler(void) {
	if (!playing) return;
	if (pg[turn].walls == 0) {			
		sendAlert("No walls available, move instead", 30);
		return;
	}
	if (!mode) {
		deleteAvaSquares();
		mode++;
		if (done == 1)
			LCD_DrawSquare(calcSquareRow(px.f.r), calcSquareCol(px.f.c), l_square, l_square, color1, color2);
		done = 2;
		tmp.c.r = 3;
		tmp.c.c = 3;
		tmp.o = horizontal;
		drawWall(tmp);
	} else {
		mode--;
		done = 0;
		deleteWall(tmp);
		px = pg[turn];
		getAvaSquares();
	}
}
	
void INT2button_handler(void) {
	int i;
		if (!playing) return;
	if (!mode) return;
	deleteWall(tmp);
	if (tmp.o == horizontal) tmp.o = vertical;
	else if (tmp.o == vertical) tmp.o = horizontal;
	drawWall(tmp);
	for (i=0; i<n_walls; i++)
		drawWall(listOfWalls[i]);
}

void drawWall(wall w) {
	if (w.o == horizontal)
		LCD_DrawSquare(calcSquareRow(w.c.c)-l_square-5,calcSquareCol(w.c.r)-4, 3, 61, Magenta, Magenta);
	else if (w.o == vertical)
		LCD_DrawSquare(calcSquareRow(w.c.c)-4,calcSquareCol(w.c.r)-l_square-5, 61, 3, Magenta, Magenta);

}

void deleteWall (wall w) {
	if (w.o == horizontal)
		LCD_DrawSquare(calcSquareRow(w.c.c)-l_square-5,calcSquareCol(w.c.r)-4, 3, 61, colorBg, colorBg);
	else if (w.o == vertical)
		LCD_DrawSquare(calcSquareRow(w.c.c)-4,calcSquareCol(w.c.r)-l_square-5, 61, 3, colorBg, colorBg);
}

int getPlaying(void) {
	return playing;
}

void getAvaSquares(void) {	
	if (boardChoise==two && myPlayerID!=turn) return;
	if (turn == 0)
		getAvailableMoves(available, pg[0]);              /* Graphic debugging */
	else
		getAvailableMoves(available, pg[1]);							 /* Graphic debugging */
	drawAvailable();
}

void drawPlayingInfo(void) {
	char temp[2];
		
	sprintf(temp, "%d", pg[0].walls);
	LCD_DrawSquare(0, 265, 50, 240, colorBg, colorBg);
	LCD_DrawSquare(4, 265, 46, 79, Blue, colorBg);
	GUI_Text(5, 270, (uint8_t *) " Player 1", Blue, colorBg);
	GUI_Text(5, 290, (uint8_t *) " Walls:", Blue, colorBg);
	GUI_Text(69, 290, (uint8_t *) temp, Blue, colorBg);
	sprintf(temp, "%d", pg[1].walls);
	LCD_DrawSquare(97, 265, 46, 46, color1, colorBg);
	LCD_DrawSquare(156, 265, 46, 79, Red, colorBg);
	GUI_Text(157, 270, (uint8_t *) " Player 2", Red, colorBg);
	GUI_Text(157, 290, (uint8_t *) " Walls:", Red, colorBg);
	GUI_Text(221, 290, (uint8_t *) temp, Red, colorBg);
}

void sendAlert(char *tmp, int init) {
	alert = 1;
	GUI_Text(init, 282, (uint8_t *) tmp, color1, color2);
	init_timer(1, 0.08 * 25000000);    // 2 * 25000000
	enable_timer(1);
}

void movePlayer(direction dir) {
	int i, j;
	
	if (!playing) return;
	if (boardChoise == two && turn != myPlayerID) return;
		switch (dir) {
			case d_down:
				if (!mode) {
					for (i=0; i<k; i++) {
						if ((pg[turn].f.r+1 == available[i].r || pg[turn].f.r+2 == available[i].r) && pg[turn].f.c == available[i].c) {
							px.f = available[i];
							done = 1;
							for (j=0; j<k; j++) 
									if (j!=i)
										LCD_DrawSquare(calcSquareRow(available[j].c), calcSquareCol(available[j].r), l_square, l_square, color1, color2);
									else
										LCD_DrawSquare(calcSquareRow(available[j].c), calcSquareCol(available[j].r), l_square, l_square, Yellow, Yellow2);
							return;
						}
					}
				}
				else {
					deleteWall(tmp);
					if (tmp.c.r < 6) {
						tmp.c.r = tmp.c.r+1;
						done = 2;
					}
					drawWall(tmp);
					for (i=0; i<n_walls; i++)
						drawWall(listOfWalls[i]);
					return;
				}
				break;
			case d_left:
				if (!mode) {
					for (i=0; i<k; i++) {
						if (pg[turn].f.r == available[i].r && (pg[turn].f.c-1 == available[i].c || pg[turn].f.c-2 == available[i].c)) {
							px.f = available[i];
							done = 1;
							for (j=0; j<k; j++) 
									if (j!=i)
										LCD_DrawSquare(calcSquareRow(available[j].c), calcSquareCol(available[j].r), l_square, l_square, color1, color2);
									else
										LCD_DrawSquare(calcSquareRow(available[j].c), calcSquareCol(available[j].r), l_square, l_square, Yellow, Yellow2);
							return;
						}
					}
				}
				else {
					deleteWall(tmp);
					if (tmp.c.c > 1) {
						tmp.c.c = tmp.c.c-1;
						done = 2;
					}
					drawWall(tmp);
					for (i=0; i<n_walls; i++)
						drawWall(listOfWalls[i]);
					return;
				}
				break;
			case d_right:
				if (!mode) {
					for (i=0; i<k; i++) {
						if (pg[turn].f.r == available[i].r && (pg[turn].f.c+1 == available[i].c || pg[turn].f.c+2 == available[i].c)) {
							px.f = available[i];
							done = 1;
							for (j=0; j<k; j++) 
									if (j!=i)
										LCD_DrawSquare(calcSquareRow(available[j].c), calcSquareCol(available[j].r), l_square, l_square, color1, color2);
									else
										LCD_DrawSquare(calcSquareRow(available[j].c), calcSquareCol(available[j].r), l_square, l_square, Yellow, Yellow2);
							return;
						}
					}
				}
				else {
					deleteWall(tmp);
					if (tmp.c.c < 6) {
						tmp.c.c = tmp.c.c+1;
						done = 2;
					}
					drawWall(tmp);
					for (i=0; i<n_walls; i++)
						drawWall(listOfWalls[i]);
					return;
				}
				break;
			case d_up:
				if (!mode) {
					for (i=0; i<k; i++) {
						if ((pg[turn].f.r-1 == available[i].r || pg[turn].f.r-2 == available[i].r) && pg[turn].f.c == available[i].c) {
							px.f = available[i];
							done = 1;
							for (j=0; j<k; j++) 
										if (j!=i)
											LCD_DrawSquare(calcSquareRow(available[j].c), calcSquareCol(available[j].r), l_square, l_square, color1, color2);
										else
										LCD_DrawSquare(calcSquareRow(available[j].c), calcSquareCol(available[j].r), l_square, l_square, Yellow, Yellow2);
								return;
						}
					}
				}
				else {
					deleteWall(tmp);
					if (tmp.c.r > 1) {
						tmp.c.r = tmp.c.r-1;
						done = 2;
					}
					drawWall(tmp);
					for (i=0; i<n_walls; i++)
						drawWall(listOfWalls[i]);
					return;
				}
				break;
			case d_downleft:
				if (!mode) {
					for (i=0; i<k; i++) {
						if (pg[turn].f.r+1 == available[i].r && pg[turn].f.c-1 == available[i].c) {
							px.f = available[i];
							done = 1;
							for (j=0; j<k; j++) 
									if (j!=i)
										LCD_DrawSquare(calcSquareRow(available[j].c), calcSquareCol(available[j].r), l_square, l_square, color1, color2);
									else
										LCD_DrawSquare(calcSquareRow(available[j].c), calcSquareCol(available[j].r), l_square, l_square, Yellow, Yellow2);
							return;
						}
					}
				}
				break;
			case d_downright:
				if (!mode) {
					for (i=0; i<k; i++) {
						if (pg[turn].f.r+1 == available[i].r && pg[turn].f.c+1 == available[i].c) {
							px.f = available[i];
							done = 1;
							for (j=0; j<k; j++) 
									if (j!=i)
										LCD_DrawSquare(calcSquareRow(available[j].c), calcSquareCol(available[j].r), l_square, l_square, color1, color2);
									else
										LCD_DrawSquare(calcSquareRow(available[j].c), calcSquareCol(available[j].r), l_square, l_square, Yellow, Yellow2);
							return;
						}
					}
				}
				break;
			case d_upleft:
				if (!mode) {
					for (i=0; i<k; i++) {
						if (pg[turn].f.r-1 == available[i].r && pg[turn].f.c-1 == available[i].c) {
							px.f = available[i];
							done = 1;
							for (j=0; j<k; j++) 
									if (j!=i)
										LCD_DrawSquare(calcSquareRow(available[j].c), calcSquareCol(available[j].r), l_square, l_square, color1, color2);
									else
										LCD_DrawSquare(calcSquareRow(available[j].c), calcSquareCol(available[j].r), l_square, l_square, Yellow, Yellow2);
							return;
						}
					}
				}
				break;
			case d_upright:
				if (!mode) {
					for (i=0; i<k; i++) {
						if (pg[turn].f.r-1 == available[i].r && pg[turn].f.c+1 == available[i].c) {
							px.f = available[i];
							done = 1;
							for (j=0; j<k; j++) 
									if (j!=i)
										LCD_DrawSquare(calcSquareRow(available[j].c), calcSquareCol(available[j].r), l_square, l_square, color1, color2);
									else
										LCD_DrawSquare(calcSquareRow(available[j].c), calcSquareCol(available[j].r), l_square, l_square, Yellow, Yellow2);
							return;
						}
					}
				}
				break;
			default:
				break;
		}
	
	sendAlert("Move not valid. Try again!", (240-8*26)/2);
}

void confirmMove(void) {
	switch (done) {		
		case 0:
			sendAlert("Choose an action", (240-8*16)/2);
			return;
		case 1:
			LCD_DrawSquare(calcSquareRow(pg[turn].f.c), calcSquareCol(pg[turn].f.r), l_square, l_square, color1, color2);
			pg[turn].f = px.f;
			LCD_DrawSquare(calcSquareRow(pg[turn].f.c), calcSquareCol(pg[turn].f.r), l_square, l_square, pg[turn].pcolor, pg[turn].pcolor);
			break;
		
		case 2:
			if (checkWall()) {			// check if available wall
				pg[turn].walls--;	
				if (pg[turn].choise == NPC) drawWall(listOfWalls[n_walls-1]);
			}				
			else {
				sendAlert("Cannot insert a wall here", (240-8*25)/2);
				return;
			}
			break;
	}
	
	history = turn << 24;
	history += mode << 20;
	if (!mode) {  
		history += pg[turn].f.r << 8;
		history += pg[turn].f.c;
	} else {
		history += tmp.o << 16;
		history += (tmp.c.r-1) << 8;
		history += tmp.c.c-1;
	}
	
	n_moves++;
	if (boardChoise == two) sendMsg();
	if (done == 1) checkWin();
	changeTurn();
	return;
}

void drawWinPage(int winner) {
	char phr[15];
	LCD_Clear(colorBg);
	
	GUI_Text(80, 40, (uint8_t *) " Quoridor ", titleColor, colorBg);
	LCD_DrawSquare(90, 60, 20, 20, Blue, Blue);
	LCD_DrawSquare(127, 60, 20, 20, Red, Red);
	
	sprintf(phr, "Player %d wins!", winner);
	if (winner == 1)
		GUI_Text(70, 100, (uint8_t *) phr, Blue, colorBg);
	else
		GUI_Text(70, 100, (uint8_t *) phr, Red, colorBg);
	
	LCD_DrawSquare(26, 228, 20, 188, Blue, colorBg);
	GUI_Text(30, 230, (uint8_t *) "Press INT0 key to start", Blue, colorBg);
}

void checkWin(void) {
	if (pg[0].f.r == 6) {
		playing = 0;
		disable_timer(0);
		reset_timer(0);
		myPlayerID = -1;
		received = 0;
		sent = 0;
		status = initial;
		gamerChoise = g_none;
		drawWinPage(1);
	}
	else if (pg[1].f.r == 0) {
		playing = 0;
		disable_timer(0);
		reset_timer(0);
		myPlayerID = -1;
		received = 0;
		sent = 0;
		status = initial;
		gamerChoise = g_none;
		drawWinPage(2);
	}
	else return;
	
	
}

int checkWall(void) {
	int i;
	
	listOfWalls[n_walls++] = tmp;
	if (!checkFlooding(pg[0], 6) || !checkFlooding(pg[1], 0)) {
		n_walls--;
		return 0;
	}
	
	for (i=0; i<n_walls-1; i++)
		if (!checkCrosses(i)) {
			n_walls--;
			return 0;
		}
	
	return 1;
}

int euclideanDistance(coordinate a, coordinate b) {
	return (a.r-b.r)*(a.r-b.r)+(a.c-b.c)*(a.c-b.c);
}

int checkFlooding(player p, int winVal) {
	int i, j, z, flag=1;
	int flooding[7][7];
	coordinate val[4];
	
	for (i=0; i<7; i++) {
		for (j=0; j<7; j++)
			flooding[i][j] = 0;
	}
	flooding[p.f.r][p.f.c] = 1;
	
	while(flag) {
		flag = 0;
		for (i=0; i<7; i++) {
			for (j=0; j<7; j++) {
				if (flooding[i][j] == 1) {
					px.f.r = i;
					px.f.c = j;
					getAvailableMoves(val, px);
					for(z=0; z<k; z++) {
						if (flooding[val[z].r][val[z].c] == 0) {
							flag = 1;
							flooding[val[z].r][val[z].c] = 1;
						}
						if (val[z].r == winVal && flooding[val[z].r][val[z].c] >= 1)
								return 1;
					}
					flooding[i][j] = 2;
				}
			}
		}
	}
		
	return 0;
}

int checkCrosses(int i) {
	switch (tmp.o) {
		case horizontal:
			if (listOfWalls[i].o == horizontal && tmp.c.r==listOfWalls[i].c.r && euclideanDistance(tmp.c, listOfWalls[i].c)<=1)
				return 0;
			else if (listOfWalls[i].o == vertical && euclideanDistance(tmp.c, listOfWalls[i].c)<1)
				return 0;
			break;
		case vertical:
			if (listOfWalls[i].o == vertical && tmp.c.c==listOfWalls[i].c.c && euclideanDistance(tmp.c, listOfWalls[i].c)<=1)
				return 0;
			else if (listOfWalls[i].o == horizontal && euclideanDistance(tmp.c, listOfWalls[i].c)<1)
				return 0;
			break;
		default: 
			break;
	}
	
	return 1;
}

void sendMsg(void) {
	CAN_msg CAN_TxMsg;
	
	if (status == numBoard) {
		CAN_TxMsg.id = 0;
		CAN_TxMsg.len = 1;
		CAN_TxMsg.format = 0;
		CAN_TxMsg.type = 0;
	}
	
	else if (status == chooseOpposite) {
		CAN_TxMsg.id = myPlayerID;
		CAN_TxMsg.len = 1;
		CAN_TxMsg.format = 0;
		CAN_TxMsg.type = 0;
	}
	
	else if (status == gameField && !received) {
			CAN_TxMsg.id = myPlayerID;
			CAN_TxMsg.len = 1;
			CAN_TxMsg.format = 0;
			CAN_TxMsg.type = 0;
	}
	else {
			CAN_TxMsg.id = myPlayerID;
			*(uint32_t *) &CAN_TxMsg.data[0] = history;
		/*
			CAN_TxMsg.data[0] = history & 0xFF;										// X
			CAN_TxMsg.data[1] = (history >> 8) & 0xFF;						// Y
			CAN_TxMsg.data[2] = (history >> 16) & 0xF;						// Vertical/Horizontal
			CAN_TxMsg.data[3] = (history >> 20) & 0xF;						// Move/Wall
			CAN_TxMsg.data[4] = (history >> 24) & 0xFF; 					// PlayerID
		*/
			CAN_TxMsg.len = 4;
			CAN_TxMsg.format = 0;
			CAN_TxMsg.type = 0;
	}
	
	CAN_wrMsg(1, &CAN_TxMsg);
}

void updateGame(CAN_msg msg) {
	int temp;	
	uint32_t h_tmp;
	
	if (status == numBoard || status == initial) {
		if (myPlayerID == -1) {
			boardChoise = two;
			drawMenuOpposite();
			myPlayerID = 1;
			status = chooseOpposite;
			gamerChoise = g_none;
			CAN_TxMsg.id = 1;
			CAN_TxMsg.data[0] = 1;
			CAN_TxMsg.len = 1;
			CAN_TxMsg.format = 0;
			CAN_TxMsg.type = 0;
			CAN_wrMsg(1, &CAN_TxMsg);
		}
		else {
			status = chooseOpposite;
		}
		return;
	}
	
	if (status == chooseOpposite) {
		received = 1;
		if (received && sent) startGame();
		return;
	}
	
	if (myPlayerID == 0) temp = 1;
	else temp = 0;
	
	if (msg.len == 0) return;
	enable_timer(0);
	
	h_tmp = *(uint32_t *) &msg.data[0];
	
	if ((h_tmp >> 20 & 0xF) == 0 && (h_tmp >> 16 & 0xF) != 0) {
		changeTurn();
		return;
	}
	else if (((h_tmp >> 20) & 0xF) == 0) {
		LCD_DrawSquare(calcSquareRow(pg[temp].f.c), calcSquareCol(pg[temp].f.r), l_square, l_square, color1, color2);
			pg[temp].f.c = h_tmp & 0xFF;
			pg[temp].f.r = (h_tmp >> 8) & 0xFF ;
			LCD_DrawSquare(calcSquareRow(pg[temp].f.c), calcSquareCol(pg[temp].f.r), l_square, l_square, pg[turn].pcolor, pg[turn].pcolor);
			checkWin();
	}
	else if (((h_tmp >> 20) & 0xF) != 0) {
		pg[temp].walls--;
		if (((h_tmp >> 16) & 0xF) == 0) listOfWalls[n_walls].o = vertical;
		else listOfWalls[n_walls].o = horizontal;
		listOfWalls[n_walls].c.c = (h_tmp & 0xFF) + 1;
		listOfWalls[n_walls].c.r = ((h_tmp >> 8) & 0xFF) + 1;
		drawWall(listOfWalls[n_walls++]);
	}
	changeTurn();
}

int tryUp(player p) {
	int i;
	getAvailableMoves(available, p);
	for (i=0 ;i<k; i++)
		if (available[i].r==p.f.r-1 || available[i].r==p.f.r-2) 
			return i;
		
	return -1;
}

int tryDown(player p) {
	int i;
	getAvailableMoves(available, p);
	for (i=0 ;i<k; i++)
		if (available[i].r==p.f.r+1 || available[i].r==p.f.r+2) 
			return i;
		
	return -1;
}

int tryLeft(player p) {
	int i;
	getAvailableMoves(available, p);
	for (i=0 ;i<k; i++)
		if (available[i].c==p.f.c-1 || available[i].c==p.f.c-2) 
			return i;
		
	return -1;
}

int tryRight(player p) {
	int i;
	getAvailableMoves(available, p);
	for (i=0 ;i<k; i++)
		if (available[i].c==p.f.c+1 || available[i].c==p.f.c+2) 
			return i;
		
	return -1;
}

int canGoThere(coordinate *v, int y, int x) {
	int i;
	
	for (i=0; i<k; i++)
		if (v[i].r == y && v[i].c == x)
			return 1;
			
	return 0;
}

void searchPreceding(char mat[][7], int *x, int *y) {
	int i, j, a, b, found = 1;
	coordinate ava[8];
	player p_tmp;
	
	while (mat[*x][*y] != 2 && found) {
		found = 0;
		a = *x;
		b = *y;
		for (i=*x-2; i<=*x+2 && !found; i++) {
			if (i <= 0 || i >= 6) continue;
			for (j=*y-2; j<=*y+2 && !found; j++) {
				if (j < 0 || j > 6) continue;
				p_tmp.f.r = i;
				p_tmp.f.c = j;
				getAvailableMoves(ava, p_tmp);
				if (mat[*x][*y] == mat[i][j]+1 && canGoThere(ava, a, b)) {
					*x = i;
					*y = j;
					found = 1;
				}
			}
		}
	}
}

int searchShortestPath(player p, int winVal, int conclude) {
	char mat[7][7] = {0};
	coordinate ava[8];
	player p_tmp;
	int i, j, v, entered=1, min = 90;
	direction d_tmp;
	
	
	mat[p.f.r][p.f.c] = 1;
		
  while (entered) { 
		entered = 0;
		for (i=0; i<7; i++) {
			for (j=0; j<7; j++) {
				if (mat[i][j] != 0) {
					p_tmp.f.r = i;
					p_tmp.f.c = j;
					getAvailableMoves(ava, p_tmp);
					for (v=0; v<k; v++) {
						if (mat[ava[v].r][ava[v].c] == 0) {
							mat[ava[v].r][ava[v].c] = mat[p_tmp.f.r][p_tmp.f.c]+1;
							entered = 1;
						}								
					}
				}
			}
		}
	}
	
	for (v=0; v<7; v++) {
		if (min > mat[winVal][v] && mat[winVal][v] != 0) {
			i = winVal;
			j = v;
 			searchPreceding(mat, &i, &j);
			min = mat[winVal][v];
		}
	}
		
	if (i<p.f.r && j<p.f.c) d_tmp = d_upleft;
	else if (i<p.f.r && j==p.f.c) d_tmp = d_up;
	else if (i<p.f.r && j>p.f.c) d_tmp = d_upright;
	else if (i==p.f.r && j<p.f.c) d_tmp = d_left;
	else if (i==p.f.r && j>p.f.c) d_tmp = d_right;
	else if (i>p.f.r && j<p.f.c) d_tmp = d_downleft;
	else if (i>p.f.r && j==p.f.c) d_tmp = d_down;
	else if (i>p.f.r && j>p.f.c) d_tmp = d_downright;
		
	if (conclude) {
		getAvailableMoves(available, p);
		movePlayer(d_tmp);
	}
		
	return min;
}

int calcWallChanger(player p, int winVal) {
	return searchShortestPath(p, winVal, 0);
}

int tryInsertWall(void) {
	int i, j, max = -1, value;
	wall w_max;
	int b0, b1, a0, a1;
	
	b0 = calcWallChanger(pg[0], 6);
	b1 = calcWallChanger(pg[1], 0);
	
	for (i=1; i<7; i++) {
		for (j=1; j<7; j++) {
			tmp.c.r = i;
			tmp.c.c = j;
			tmp.o = horizontal;
			if (checkWall()) {
				// TODO
				a0 = calcWallChanger(pg[0], 6);
				a1 = calcWallChanger(pg[1], 0);
				if (turn == 0)
					value = 6*(a1-b1)-7*(a0-b0);
				else
					value = 6*(a0-b0)-7*(a1-b1);
				n_walls--;
				if (max < value) {
					max = value;
					w_max = tmp;
					done = 2;
				}
			}
			tmp.o = vertical;
			if (checkWall()) {
				//TODO
				if (turn == 0)
					value = 6*(a1-b1)-7*(a0-b0);
				else
					value = 6*(a0-b0)-7*(a1-b1);
				n_walls--;
				if (max < value) {
					max = value;
					w_max = tmp;
					done = 2;
				}
			}
		}
	}
	
	if (done == 2) {
		mode = 1;
		tmp = w_max;
		confirmMove();
		return 1;
	}
	
	return 0;
}

void moveNPC(void) {	
	if (turn == 0) {
		if (searchShortestPath(pg[0], 6, 0) > searchShortestPath(pg[1], 0, 0))
		 if (pg[0].walls>0 && tryInsertWall()) 
			 return;
		searchShortestPath(pg[0], 6, 1);
	}
	else {
 		if (searchShortestPath(pg[0], 6, 0) < searchShortestPath(pg[1], 0, 0))
		 if (pg[1].walls>0 && tryInsertWall()) 
			 return;
		 
 		searchShortestPath(pg[1], 0, 1);
	}
	
	confirmMove();
}

/*********************************************************************************************************
      END FILE
*********************************************************************************************************/
