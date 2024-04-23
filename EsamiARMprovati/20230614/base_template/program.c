#include "program.h"
#include "led/led.h"
#include "timers/timers.h"
#include "buttons/buttons.h"
#include "RIT/RIT.h"

extern int DIFF_MAX_MIN(int buffer[], unsigned int pos);

int buffer[N];
unsigned int pos;
int flag = 0;

void resetBuffer() {
	int i;
	for (i=0; i<N; i++) buffer[i]=0;
	pos = 0;
	flag = 0;
	TIMER_setValue(TIMER_0, TIMER_matchReg0, 1.66*TIME_100MS, TIMER_reset_interrupt);
	TIMER_enable(TIMER_0);
	LED_Out(0);
}

void handleRIT() {
		BTN_updateStatusAll();
}

void handleTIMER0() {
	int val;
	
	if (pos == N) return;
	val = TIMER_getCurrentCounter(TIMER_3);
	val &= 0xFF00;
	val = val >> 8;
	buffer[pos++] = val;
	LED_Out(val);
}

void handleINT0() {
	int diff=0;
	
	if (flag) return;
	TIMER_disable(TIMER_0);
	flag = 1;
	if (pos == 0) return;
	diff = DIFF_MAX_MIN(buffer, pos-1) & 0xFF;
	
	LED_Out(diff);
}

void handleKEY1() {
	resetBuffer();
}

void startProgram() {
	LED_init();
	init_RIT(TIME_50MS_RIT);
	enable_RIT();
	
	TIMER_setValue(TIMER_3, TIMER_matchReg0, 0.5*TIME_100MS, TIMER_reset);
	TIMER_enable(TIMER_3);
	resetBuffer();
}
