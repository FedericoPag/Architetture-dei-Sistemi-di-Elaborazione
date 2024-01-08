#include "button.h"
#include "lpc17xx.h"

#include "../led/led.h"

char counter = 0;

// Into 0
void EINT0_IRQHandler (void)	  
{
	counter = 0;
	LED_Out(counter);
  LPC_SC->EXTINT &= (1 << 0);     /* clear pending interrupt         */
	counter = 0;
}

// Key 1
void EINT1_IRQHandler (void)	  
{
	counter++;
  LED_Out(counter);
	LPC_SC->EXTINT &= (1 << 1);     /* clear pending interrupt         */
}

// Key 2
void EINT2_IRQHandler (void)	  
{
	counter--;
	LED_Out(counter);
  LPC_SC->EXTINT &= (1 << 2);     /* clear pending interrupt         */    
}
