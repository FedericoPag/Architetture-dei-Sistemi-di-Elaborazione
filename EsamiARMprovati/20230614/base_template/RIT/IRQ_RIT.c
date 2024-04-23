/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           IRQ_RIT.c
** Last modified Date:  2014-09-25
** Last Version:        V1.00
** Descriptions:        functions to manage T0 and T1 interrupts
** Correlated files:    RIT.h
**--------------------------------------------------------------------------------------------------------
*********************************************************************************************************/
#include "../utils/NVIC.h"
#include "RIT.h"
#include "lpc17xx.h"
#include "../program.h"


/******************************************************************************
** Function name:		RIT_IRQHandler
**
** Descriptions:		REPETITIVE INTERRUPT TIMER handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/

void RIT_IRQHandler(void) {
	
	handleRIT();
	
	myNVIC_clearInterrupt(myNVIC_rit); /* clear interrupt flag */
	return;
}

/******************************************************************************
**                            End Of File
******************************************************************************/
