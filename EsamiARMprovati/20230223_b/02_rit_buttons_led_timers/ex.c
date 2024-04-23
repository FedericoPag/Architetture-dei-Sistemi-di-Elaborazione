#include "ex.h"
#include "led/led.h"
#include "RIT/RIT.h"
#include "buttons/buttons.h"
#include "timers/timers.h"

extern unsigned int concat_sum(unsigned short int VETT[], unsigned int dim, int* alarm);

#define N 9

unsigned short int VETT[N], VAR;
int alarm;
unsigned int pos, time, isOn;


void resetAll() {
	int i;
	VAR = 0;
	pos = 0;
	time = 0;
	for (i=0; i<N; i++) VETT[i] = 0;
}

void handleTIMER0() {
	if (!isOn) {
		LED_Out(255);
		isOn++;
	}
	else {
		LED_Out(0);
		isOn--;
	}
}

void handleTIMER3() {
	unsigned int val=0;
	
	TIMER_disable(TIMER_0);
	LED_Out(0);
	VETT[pos++] = VAR;
	VAR = 0;
	val = concat_sum(VETT, pos, &alarm);
	if (alarm == 0) {
		val = (val>>4) & 0xFF; 
		LED_Out(val);
	}
	else if (alarm == -1) {
		TIMER_setValue(TIMER_0, TIMER_matchReg0, 0.25*TIME_1S, TIMER_reset_interrupt);
		TIMER_enable(TIMER_0);
	}
	
	if (pos == N) resetAll();
}

void handleKEY1_released() {
	if (time < 300)
		VAR++;
	else
		VAR *= 2 * (int)(time/300);
	
	time = 0;
}

void handleRIT() {
	if (BTN_updateStatus(BTN_key1)!=BTN_release) time += 50;
}

void startProgram() {
	resetAll();
	
	LED_init();
	init_RIT(TIME_50MS_RIT);
	enable_RIT();
	TIMER_setValue(TIMER_3, TIMER_matchReg0, 10*TIME_1S, TIMER_reset_interrupt);
	TIMER_enable(TIMER_3);
}
