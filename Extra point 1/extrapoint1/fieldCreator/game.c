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

#include "../fieldCreator/game.h"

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
/* Temporary variables */
player px;														// player tmp
wall tmp;															// wall tmp
volatile int n_walls;									// number of total walls inserted
coordinate available[4];							// contains available moves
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
	// Player 1
	pg[0].f.r = 0;
	pg[0].f.c = 3;
	pg[0].pcolor = Blue;
	pg[0].walls = 8;
	LCD_DrawSquare(calcSquareRow(pg[0].f.c), calcSquareCol(pg[0].f.r), l_square, l_square, pg[0].pcolor, pg[0].pcolor);
	// Player 2
	pg[1].f.r = 6;
	pg[1].f.c = 3;
	pg[1].pcolor = Red;
	pg[1].walls = 8;
	LCD_DrawSquare(calcSquareRow(pg[1].f.c), calcSquareCol(pg[1].f.r), l_square, l_square, pg[1].pcolor, pg[1].pcolor);
		
	/* Menu:
	** turn = 0 -> Player 1's turn
	** turn = 1 -> Player 2's turn
	*/
	turn = 0;
	n_walls = 0;
	getAvaSquares();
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
	init_timer(0, 0.08 * 25000000);    // It has to be changed to 0.08*25000000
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
	sendAlert("Changing turn", 70);
	getAvaSquares();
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
		history += 0 << 16;
		history += mode << 16;	 
		history += 1 << 12;
		history += pg[turn].f.c << 8;
		history += pg[turn].f.r;
		deleteWall(tmp);
		deleteAvaSquares();
		changeTurn();
	}
}

void drawAvailable(void) {
	int i;
	for (i=0; i<k; i++)
		LCD_DrawSquare(calcSquareRow(available[i].c), calcSquareCol(available[i].r), l_square, l_square, Yellow, Yellow2);
}

void getAvailableMoves(coordinate *available, player p) {
	int i, j, v, flag;
	k = 0;
	
	for (i=p.f.r-1; i<7 && i<=p.f.r+1; i++) {
		for (j=p.f.c-1; j<7 && j<=p.f.c+1; j++) {
			flag = 0;
			if (i != p.f.r || j != p.f.c) {
				if (i != -1 && j != -1 && (i==p.f.r || j==p.f.c)) {
					if ((pg[0].f.r == i && pg[0].f.c == j) || (pg[1].f.r == i && pg[1].f.c == j)) {
						flag = 2;
					}
					
					for (v=0; v<n_walls; v++) {
						switch (listOfWalls[v].o) {
							case horizontal:
								if (i>p.f.r) {
									if ((j==listOfWalls[v].c.c && i==listOfWalls[v].c.r) || (j==listOfWalls[v].c.c-1 && i==listOfWalls[v].c.r))
										flag = 1;
								}
								else if (i<p.f.r) {
									if ((j==listOfWalls[v].c.c && i==listOfWalls[v].c.r-1) || (j==listOfWalls[v].c.c-1 && i==listOfWalls[v].c.r-1))
										flag = 1;
								}
								break;
							case vertical:
								if (j>p.f.c) {
									if ((j==listOfWalls[v].c.c && i==listOfWalls[v].c.r) || (j==listOfWalls[v].c.c && i==listOfWalls[v].c.r-1))
										flag = 1;
								}
								else if (j<p.f.c) {
									if ((j==listOfWalls[v].c.c-1 && i==listOfWalls[v].c.r) || (j==listOfWalls[v].c.c-1 && i==listOfWalls[v].c.r-1))
										flag = 1;
								}
								break;
							default:
								break;
						}
					}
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
						
						for (v=0; v<n_walls && flag!=1; v++) {
							switch (listOfWalls[v].o) {
								case horizontal:
									if (i>p.f.r) {
										if ((available[k].c==listOfWalls[v].c.c && available[k].r==listOfWalls[v].c.r) || (available[k].c==listOfWalls[v].c.c-1 && available[k].r==listOfWalls[v].c.r))
											flag = 1;
									}
									else if (i<p.f.r) {
										if ((available[k].c==listOfWalls[v].c.c && available[k].r==listOfWalls[v].c.r-1) || (available[k].c==listOfWalls[v].c.c-1 && available[k].r==listOfWalls[v].c.r-1))
											flag = 1;
									}
									break;
								case vertical:
									if (j>p.f.c) {
										if ((available[k].c==listOfWalls[v].c.c && available[k].r==listOfWalls[v].c.r) || (available[k].c==listOfWalls[v].c.c && available[k].r==listOfWalls[v].c.r-1))
											flag = 1;
									}
									else if (j<p.f.c) {
										if ((available[k].c==listOfWalls[v].c.c-1 && available[k].r==listOfWalls[v].c.r) || (available[k].c==listOfWalls[v].c.c-1 && available[k].r==listOfWalls[v].c.r-1))
											flag = 1;
									}
									break;
								default:
									break;
							}
						}
						if (flag == 2) k++;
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
	LCD_Clear(colorBg);
	
	GUI_Text(80, 40, (uint8_t *) " Quoridor ", titleColor, colorBg);
	LCD_DrawSquare(90, 60, 20, 20, Blue, Blue);
	LCD_DrawSquare(127, 60, 20, 20, Red, Red);
	
	LCD_DrawSquare(26, 228, 20, 188, Blue, colorBg);
	GUI_Text(30, 230, (uint8_t *) "Press INT0 key to start", Blue, colorBg);
}

void INT0button_handler(void) {
	playing = 0;
	launchField();
	startGame();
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
	init_timer(1, 0.1 * 25000000);    // 0.1 * 25000000
	enable_timer(1);
}

void movePlayer(direction dir) {
	int i, j;
	
	if (!playing) return;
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
			default:
				break;
		}
	
	sendAlert("Move not valid. Try again!", 25);
}

void confirmMove(void) {
	switch (done) {		
		case 0:
			sendAlert("Cannot confirm without an action", 15);
			return;
		case 1:
			LCD_DrawSquare(calcSquareRow(pg[turn].f.c), calcSquareCol(pg[turn].f.r), l_square, l_square, color1, color2);
			pg[turn].f = px.f;
			LCD_DrawSquare(calcSquareRow(pg[turn].f.c), calcSquareCol(pg[turn].f.r), l_square, l_square, pg[turn].pcolor, pg[turn].pcolor);
			break;
		
		case 2:
			if (checkWall())			// check if available wall
				pg[turn].walls--;			
			else {
				sendAlert("Cannot insert a wall here", 30);
				return;
			}
			break;
	}
	
	history = turn << 24;
	history += mode << 16;
	history += 0 << 12;
	if (!mode) {  
		history += pg[turn].f.c << 8;
		history += pg[turn].f.r;
	} else {
		history += tmp.o << 12;
		history += tmp.c.c << 8;
		history += tmp.c.r;
	}
	
	n_moves++;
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
		disable_timer(1);
		playing = 0;
		drawWinPage(1);
	}
	else if (pg[1].f.r == 0) {
		disable_timer(1);
		playing = 0;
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

/*********************************************************************************************************
      END FILE
*********************************************************************************************************/
