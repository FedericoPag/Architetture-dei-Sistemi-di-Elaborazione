#include "menu.h"

volatile page status;
volatile boards boardChoise;
volatile gamer gamerChoise;

void drawMenuBoard(void) {
	LCD_Clear(White);
	
	GUI_Text(80, 40, (uint8_t *) " Quoridor ", Red, White);
	GUI_Text((240-8*10)/2, 80, (uint8_t *) "Select the", Black, White);
	GUI_Text((240-8*9)/2, 100, (uint8_t *) "GAME MODE", Black, White);
	
	boardChoise = b_none;
	LCD_DrawSquare(65, 170, 25, 110, Black, Grey);
	GUI_Text((240-8*12)/2, 174, (uint8_t *) "Single Board", Black, Grey);
	LCD_DrawSquare(65, 200, 25, 110, Black, Grey);
	GUI_Text((240-8*10)/2, 204, (uint8_t *) "Two Boards", Black, Grey);
}

void drawMenuOpposite(void) {
	LCD_Clear(White);
	
	GUI_Text(80, 40, (uint8_t *) " Quoridor ", Red, White);
	if (boardChoise == single) {
		GUI_Text((240-8*20)/2, 80, (uint8_t *) "Single Board: select", Black, White);
		GUI_Text((240-8*19)/2, 100, (uint8_t *) "the opposite player", Black, White);
	}
	else if (boardChoise == two) {
		GUI_Text((240-8*18)/2, 80, (uint8_t *) "Two Boards: select", Black, White);
		GUI_Text((240-8*11)/2, 100, (uint8_t *) "your player", Black, White);
	}
	
	LCD_DrawSquare(65, 170, 25, 110, Black, Grey);
	GUI_Text((240-8*5)/2, 174, (uint8_t *) "Human", Black, Grey);
	LCD_DrawSquare(65, 200, 25, 110, Black, Grey);
	GUI_Text((240-8*3)/2, 204, (uint8_t *) "NPC", Black, Grey);
}

void chooseSingle(void) {
	boardChoise = single;
	LCD_DrawSquare(65, 170, 25, 110, Black, Green);
	GUI_Text((240-8*12)/2, 174, (uint8_t *) "Single Board", Black, Green);
	LCD_DrawSquare(65, 200, 25, 110, Black, Grey);
	GUI_Text((240-8*10)/2, 204, (uint8_t *) "Two Boards", Black, Grey);
}

void chooseTwo(void) {
	boardChoise = two;
	LCD_DrawSquare(65, 200, 25, 110, Black, Green);
	GUI_Text((240-8*10)/2, 204, (uint8_t *) "Two Boards", Black, Green);
	LCD_DrawSquare(65, 170, 25, 110, Black, Grey);
	GUI_Text((240-8*12)/2, 174, (uint8_t *) "Single Board", Black, Grey);
}

void chooseHuman(void) {
	gamerChoise = human;
	LCD_DrawSquare(65, 170, 25, 110, Black, Green);
	GUI_Text((240-8*5)/2, 174, (uint8_t *) "Human", Black, Green);
	LCD_DrawSquare(65, 200, 25, 110, Black, Grey);
	GUI_Text((240-8*3)/2, 204, (uint8_t *) "NPC", Black, Grey);
}

void chooseNPC(void) {
	gamerChoise = NPC;
	LCD_DrawSquare(65, 200, 25, 110, Black, Green);
	GUI_Text((240-8*3)/2, 204, (uint8_t *) "NPC", Black, Green);
	LCD_DrawSquare(65, 170, 25, 110, Black, Grey);
	GUI_Text((240-8*5)/2, 174, (uint8_t *) "Human", Black, Grey);
}
