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

void RIT_IRQHandler (void)
{					
	static int J_select=0;
	static int J_down = 0;
	static int J_up = 0;
	static int J_left = 0;
	static int J_right = 0;
	// static int position=0;	
	
	
	BTN_updateStatusAll();
	
	/* Select */
	if((LPC_GPIO1->FIOPIN & (1<<25)) == 0) {
		J_select++;
		switch(J_select) {
			case 1:
				// Confirm action
				confirmMove();
				break;
			default: 
				break;
		}
	}
	else J_select = 0;
	
	/* Down */
	if((LPC_GPIO1->FIOPIN & (1<<26)) == 0){	
		/* Joytick J_Select pressed p1.25*/
		/* Joytick J_Down pressed p1.26 --> using J_DOWN due to emulator issues*/
		J_down++;
		switch(J_down){
			case 1:
				// Move down
				movePlayer(d_down);
				break;
			default:
				break;
		}
	}
	else{
			J_down=0;
	}
	
	/* Left */
	if((LPC_GPIO1->FIOPIN & (1<<27)) == 0) {
		J_left++;
		switch(J_left) {
			case 1:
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
