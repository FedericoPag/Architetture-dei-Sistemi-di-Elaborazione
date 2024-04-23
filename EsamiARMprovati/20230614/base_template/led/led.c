/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           timer.h
** Last modified Date:  2014-09-25
** Last Version:        V1.00
** Descriptions:        Atomic led init functions
** Correlated files:    lib_timer.c, funct_timer.c, IRQ_timer.c
**--------------------------------------------------------------------------------------------------------
*********************************************************************************************************/

#include "led.h"

#include "lpc17xx.h"


#define LED_NUM 8 /* Number of user LEDs                */

/*----------------------------------------------------------------------------
  Function that initializes LEDs and switch them off
 *----------------------------------------------------------------------------*/

unsigned char led_value;
const unsigned long led_mask[] = {1UL << 0, 1UL << 1, 1UL << 2, 1UL << 3, 1UL << 4, 1UL << 5, 1UL << 6, 1UL << 7};

void LED_init(void) {
	LPC_PINCON->PINSEL4 &= 0xFFFF0000;  // PIN mode GPIO (00b value per P2.0 to P2.7)
	LPC_GPIO2->FIODIR |= 0x000000FF;    // P2.0...P2.7 Output (LEDs on PORT2 defined as Output)
	/* LPC_GPIO2->FIOSET    = 0x000000FF;	//all LEDs on */
	LPC_GPIO2->FIOCLR = 0x000000FF;  // all LEDs off

	led_value = 0;
}

void LED_deinit(void) {
	LPC_GPIO2->FIODIR &= 0xFFFFFF00;  // P2.0...P2.7 Output LEDs on PORT2 defined as Output
}

/*----------------------------------------------------------------------------
  Function that turns on requested LED
 *----------------------------------------------------------------------------*/
void LED_On(unsigned int num) {
	LPC_GPIO2->FIOPIN |= led_mask[num];
	led_value = LPC_GPIO2->FIOPIN;
}

/*----------------------------------------------------------------------------
  Function that turns off requested LED
 *----------------------------------------------------------------------------*/
void LED_Off(unsigned int num) {
	LPC_GPIO2->FIOPIN &= ~led_mask[num];
	led_value = LPC_GPIO2->FIOPIN;
}

/*----------------------------------------------------------------------------
  Function that outputs value to LEDs
 *----------------------------------------------------------------------------*/
void LED_Out(unsigned int value) {
	int i;

	for(i = 0; i < LED_NUM; i++) {
		if(value & (1 << i)) {
			LED_On(i);
		} else {
			LED_Off(i);
		}
	}
	led_value = value;
}

/*----------------------------------------------------------------------------
  Function that outputs value to LEDs in reverse order
 *----------------------------------------------------------------------------*/
void LED_OutReversed(unsigned int value) {
	int i;

	for(i = 0; i < LED_NUM; i++) {
		if(value & (1 << i)) {
			LED_On(LED_NUM - i - 1);
		} else {
			LED_Off(LED_NUM - i - 1);
		}
	}
	led_value = value;
}
