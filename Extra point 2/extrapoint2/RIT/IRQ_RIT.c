/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           IRQ_RIT.c
** Last modified Date:  2014-09-25
** Last Version:        V1.00
** Descriptions:        functions to manage T0 and T1 interrupts
** Correlated files:    RIT.h
**--------------------------------------------------------------------------------------------------------
*********************************************************************************************************/
#include "lpc17xx.h"
#include "RIT.h"
#include "../led/led.h"
#include "../buttons/buttons.h"
#include "../fieldCreator/game.h"

/******************************************************************************
** Function name:		RIT_IRQHandler
**
** Descriptions:		REPETITIVE INTERRUPT TIMER handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/

volatile int down=0;
extern char led_value;
extern page status;
extern boards boardChoise;
extern gamer gamerChoise;
extern int myPlayerID;
extern int received;
extern int sent;

void RIT_IRQHandler (void)
{					
	static int J_select=0;
	static int J_downleft = 0;
	static int J_upleft = 0;
	static int J_downright = 0;
	static int J_upright = 0;
	static int J_down = 0;
	static int J_up = 0;
	static int J_left = 0;
	static int J_right = 0;
	
	
	
	BTN_updateStatusAll();
	
	/* Select */
	if((LPC_GPIO1->FIOPIN & (1<<25)) == 0) {
		J_select++;
		switch(J_select) {
			case 1:
				if (status == initial) return;
				else if (status == numBoard) {
					switch (boardChoise) {
						case b_none:
							sendAlert("Choose an option", 50);
							break;
						case single:
							drawMenuOpposite();
							status = chooseOpposite;
							gamerChoise = g_none;
							break;
						case two:
							drawMenuOpposite();
							myPlayerID = 0;
							sendMsg();
							gamerChoise = g_none;
							break;
						default:
							break;
					}
				}				
				else if (status == chooseOpposite) {
					switch (gamerChoise) {
						case g_none:
							sendAlert("Choose an option", 50);
							break;
						case human:
							if (boardChoise == two) {
								sent = 1;
								sendMsg();
								if (received) startGame();
							}
							else startGame();
							break;
						case NPC:
							if (boardChoise == two) {
								sent = 1;
								sendMsg();
								if (received) startGame();
							}
							else startGame();
							break;
						default:
							break;
					}
				}
				else if (status == gameField)
					// Confirm action
					confirmMove();
				break;
			default: 
				break;
		}
	}
	else J_select = 0;
	
	// Down and Left
	if(!(LPC_GPIO1->FIOPIN & (1<<26)) && !(LPC_GPIO1->FIOPIN & (1<<27))){	
		J_downleft++;
		switch(J_downleft){
			case 1:
				if (status == gameField)
					// Move down and left
					movePlayer(d_downleft);
				break;
			default:
				break;
		}
	}
	else J_downleft = 0; 
	
		// Down and Right
	if(!(LPC_GPIO1->FIOPIN & (1<<26)) && !(LPC_GPIO1->FIOPIN & (1<<28))){	
		J_downright++;
		switch(J_downright){
			case 1:
				if (status == gameField)
					// Move down and right
					movePlayer(d_downright);
				break;
			default:
				break;
		}
	}
	else J_downright = 0;

	// Up and Left
	if(!(LPC_GPIO1->FIOPIN & (1<<27)) && !(LPC_GPIO1->FIOPIN & (1<<29))) {
		J_upleft++;
		switch(J_upleft) {
			case 1:
				if (status == gameField)
					// Move up and left
					movePlayer(d_upleft);
				break;
			default: 
				break;
		}
	}
	else J_upleft = 0;
	
	// Up and Right
	if(!(LPC_GPIO1->FIOPIN & (1<<28)) && !(LPC_GPIO1->FIOPIN & (1<<29))) {
		J_upright++;
		switch(J_upright) {
			case 1:
				if (status == gameField)
					// Move up and right
					movePlayer(d_upright);
				break;
			default: 
				break;
		}
	}
	else J_upright = 0;
	
	/* Down */
	if((LPC_GPIO1->FIOPIN & (1<<26)) == 0){	
		/* Joytick J_Select pressed p1.25*/
		/* Joytick J_Down pressed p1.26 --> using J_DOWN due to emulator issues*/
		J_down++;
		switch(J_down){
			case 1:
				if (status == initial) return;
				else if (status == numBoard)
					chooseTwo();
				else if (status == chooseOpposite)
					chooseNPC();
				else if (status == gameField)
					// Move down
					movePlayer(d_down);
				break;
			default:
				break;
		}
	}
	else J_down = 0;
	
	/* Left */
	 if((LPC_GPIO1->FIOPIN & (1<<27)) == 0) {
		J_left++;
		switch(J_left) {
			case 1:
				if (status == gameField)
					// Move left
					movePlayer(d_left);
				break;
			default: 
				break;
		}
	}
	else J_left = 0;

	/* Right */
	if((LPC_GPIO1->FIOPIN & (1<<28)) == 0) {
		J_right++;
		switch(J_right) {
			case 1:
				if (status == gameField)
					// Move right
					movePlayer(d_right);
				break;
			default: 
				break;
		}
	}
	else J_right = 0;
	
	/* Up */
	if((LPC_GPIO1->FIOPIN & (1<<29)) == 0) {
		J_up++;
		switch(J_up) {
			case 1:
				if (status == initial) return;
				else if (status == numBoard)
					chooseSingle();
				else if (status == chooseOpposite)
					chooseHuman();
				else if (status == gameField)
					// Move up
					movePlayer(d_up);
				break;
			default: 
				break;
		}
	}
	else J_up = 0;
	
  LPC_RIT->RICTRL |= 0x1;	/* clear interrupt flag */
  return;
}

/******************************************************************************
**                            End Of File
******************************************************************************/
