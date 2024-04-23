#include "ex.h"
#include "led/led.h"
#include "timers/timers.h"
#include "buttons/buttons.h"
#include "RIT/RIT.h"
#include "joystick/joystick.h"

#define N 1000

extern unsigned int compress (unsigned char VETT[], const unsigned int num, char RES[]);

unsigned char VETT[N];
unsigned char VAR, turn, value;
unsigned int times, isOn, pos, flag, x;
char res[N-1];

void resetValues() {
	int i;
	
	VAR = 0;
	turn = 0;
	value = 0;
	times = 0;
	isOn = 0;
	pos = 0;
	x = 0;
	flag = 0;
	
	for (i=0; i<N; i++) {
		VETT[i] = 0;
		if(i<N-1) res[i] = 0;
	}
	
}

void handleKEY1() {
	if (pos == N || flag) return;
	
	if (turn == 2) {
		VETT[pos++] = VAR;
		times = 0;
		TIMER_setValue(TIMER_0, TIMER_matchReg0, 0.25*TIME_1S, TIMER_reset_interrupt);
		TIMER_enable(TIMER_0);
		value = VAR;
		VAR = 0;
	}
	turn = 1;
	VAR++;
}

void handleKEY2() {
	if (pos == N || flag) return;
	
	if (turn == 1) {
		VETT[pos++] = VAR;
		times = 0;
		TIMER_setValue(TIMER_0, TIMER_matchReg0, 0.25*TIME_1S, TIMER_reset_interrupt);
		TIMER_enable(TIMER_0);
		value = VAR;
		VAR = 0;
	}
	turn = 2;
	VAR++;
}

void handleTIMER0() {
	if (times == 3) {
		LED_Out(value);
		TIMER_disable(TIMER_0);
		
	}
	else {
		if (!isOn) {
			LED_Out(value);
			times++;
			isOn++;
		}
		else {
			LED_Out(0);
			isOn--;
		}
	}
}

void handleTIMER1() {
	LED_Out(res[x++]);
	if (x == pos-1) {
		resetValues();
		TIMER_disable(TIMER_1);
	}
}

void handleJOY() {
	int n = compress(VETT, pos, res);
	flag = 1;
	x = 0;
	TIMER_setValue(TIMER_1, TIMER_matchReg0, 0.3*TIME_1S, TIMER_reset_interrupt);
	TIMER_enable(TIMER_1);
}

void handleRIT() {
	JOY_updateStatus(JOY_down);
	BTN_updateStatusAll();
}

void startProgram() {
	resetValues();
	
	JOY_init();
	LED_init();
	init_RIT(TIME_50MS_RIT);
	enable_RIT();
}

