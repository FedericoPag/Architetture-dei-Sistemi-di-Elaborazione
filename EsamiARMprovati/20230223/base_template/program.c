#include "program.h"
#include "buttons/buttons.h"
#include "led/led.h"
#include "timers/timers.h"
#include "RIT/RIT.h"

#define N 8

extern unsigned int concat_sum(unsigned short int *vett, unsigned int dim, int* alarm);

unsigned short int vett[N] = {0};
unsigned short int var = 0;
int milliseconds = 0;
int dim = 0;
int alarm = 0;
int flag=0, started=0;

void resetVett() {
	int i;
	for (i=0; i<N; i++) vett[i]=0;
	dim = 0;
}

void resetVar() {
	var = 0;
}

void handleBTNkey1_release() {
	if (milliseconds>=300)		
		var = var*2*(int)(milliseconds/300);
	else
		var++;
	
	milliseconds = 0;
}

void handleRIT() {
	if (BTN_updateStatus(BTN_key1)!=BTN_release)
		milliseconds+=50;
}

int printFromRes(int val) {
	val = val & 0xFF0;
	val = val >> 4;
	return (val & 0xFF0) >> 4;
}

void handleTimer3() {
	int res = 0;
	
	if (started) {
		started = 0;
		LED_Out(0);
		TIMER_disable(TIMER_0);
	}
	
	vett[dim++] = var;
	resetVar();
	res = concat_sum(vett, dim, &alarm);
	
	if (alarm==-1) {
		TIMER_setValue(TIMER_0, TIMER_matchReg0, 0.5*TIME_1S, TIMER_reset_interrupt);
		TIMER_enable(TIMER_0);
	}
	else 
		LED_OutReversed(printFromRes(res));
	
	started = 1;
	
	if (dim == N) resetVett();	
}

void handleTimer0 () {
	if (!flag) LED_Out(255);
	else LED_Out(0);
}

void startProgram() {
	milliseconds = 0;
	alarm = 0;
	started = 0;
	dim = 0;
	resetVett();
	resetVar();
	
	LED_init();
	init_RIT(0.5*TIME_100MS);
	enable_RIT();
	TIMER_setValue(TIMER_3, TIMER_matchReg0, 10*TIME_1S, TIMER_reset_interrupt);
	TIMER_enable(TIMER_3);
	
	LED_Out(0);
}

