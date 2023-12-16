#include "button.h"
#include "lpc17xx.h"
#include "../led/led.h"
#include "../timer/timer.h"

extern int translate_morse(char* vett_input, int vet_input_lenght, volatile char* vett_output, int vet_output_lenght, char change_symbol, char space, char sentence_end);

char vett_input[101];
char vett_output[101];
volatile int out;
int outLen, inLen, status;

void EINT0_IRQHandler (void)	  	/* INT0														 */
{
	int i;
	char tmp[] = {0,0,0,0,2,1,1,1,2,0,1,0,0,2,0,1,3,1,1,2,0,0,1,2,1,0,2,1,0,0,2,1,1,1,3,0,1,1,1,1,2,0,0,1,1,1,4};
	for (i=0; i<47; i++) vett_input[i] = tmp[i];
	outLen = 0, inLen = 0;
	out = 0;
	status = 0;
	
	disable_timer(0);
	reset_timer(0);	
	disable_timer(1);
	reset_timer(1);
	LED_Out(0);
	
	LPC_SC->EXTINT &= (1 << 0);     /* clear pending interrupt         */
}


void EINT1_IRQHandler (void)	  	/* KEY1														 */
{
  LED_Out(0);
	
	for (inLen=0; vett_input[inLen]!=4; inLen++) {
		if (vett_input[inLen]==2) outLen++;
		else if (vett_input[inLen]==3) outLen+=2;
	}
	outLen++;
	
	LED_Out(255);
	
	//Disable EINT0 and EINT2 for 3 seconds
	NVIC_DisableIRQ(EINT0_IRQn);
	NVIC_DisableIRQ(EINT2_IRQn);
	init_timer(0, 3*25000000);
	enable_timer(0);
	
	LPC_SC->EXTINT &= (1 << 1);     /* clear pending interrupt         */
}

void EINT2_IRQHandler (void)	  	/* KEY2														 */
{
	// Conversion phase
	NVIC_DisableIRQ(EINT0_IRQn);
	NVIC_DisableIRQ(EINT1_IRQn);
	
	out = translate_morse(vett_input, inLen, vett_output, outLen, 2, 3, 4);
	vett_output[outLen] = '\0';
		
	NVIC_EnableIRQ(EINT0_IRQn);
	NVIC_EnableIRQ(EINT1_IRQn);
	
	init_timer(1, 0.25*25000000);
	enable_timer(1);
		
  LPC_SC->EXTINT &= (1 << 2);     /* clear pending interrupt         */    
}

void blink(void) {
	if (!status) {
		status = 1;
		LED_Out(out);
	}
	else {
		status = 0;
		LED_Out(0);
	}
}

