#include "program.h"
#include "led/led.h"
#include "RIT/RIT.h"
#include "buttons/buttons.h"
#include "timers/timers.h"

extern int stat_satisfaction(unsigned int S, unsigned int N, unsigned int I, char* PS, char* PN, char* PI);

unsigned int S, N, I;
char PS, PN, PI;
int flag = 0, pos = 0, done = 0;
int tot = 0;

void resetStats() {
	S = 0;
	N = 0;
	I = 0;
	PS = 0;
	PN = 0;
	PI = 0;
	flag = 0;
	pos = 0;
	done = 0;
	tot = 0;
	LED_Out(0);
}

void handleTIMER0() {
	LED_Out(0);
}

void handleTIMER1() {
	switch (flag) {
		case 0: 
			LED_Out(tot);
			flag++;
			break;
		case 1: 
			if (!done) {
				pos = 0;
				TIMER_setValue(TIMER_2, TIMER_matchReg0, TIME_1S*1/10, TIMER_reset_interrupt);
				TIMER_enable(TIMER_2);
				done = 1;
			}
			else {
				TIMER_disable(TIMER_2);
				LED_Out(PS);
				flag++;
				done = 0;
			}
			break;
		case 2: 
			if (!done) {
				pos = 0;
				TIMER_setValue(TIMER_2, TIMER_matchReg0, TIME_1S*1/10, TIMER_reset_interrupt);
				TIMER_enable(TIMER_2);
				done = 1;
			}
			else {
				TIMER_disable(TIMER_2);
				LED_Out(PN);
				flag++;
				done = 0;
			}
			break;
		case 3: 
			if (!done) {
				pos = 0;
				TIMER_setValue(TIMER_2, TIMER_matchReg0, TIME_1S*1/10, TIMER_reset_interrupt);
				TIMER_enable(TIMER_2);
				done = 1;
			}
			else {
				TIMER_disable(TIMER_2);
				LED_Out(PI);
				flag++;
				done = 0;
			}
			break;
		default: 
			LED_Out(0);
			TIMER_disable(TIMER_1); 
			break;
	}
}

void handleTIMER2() {
	if (!pos) {
		pos = 1;
		switch (flag) {
			case 1: LED_Out(8); break;
			case 2: LED_Out(16); break;
			case 3: LED_Out(32); break;
			default: break;
		}
	}
	else {
		pos = 0;
		LED_Out(0);
	}
}

void handleINT0() {
	I++;
	LED_Out(32);
	TIMER_setValue(TIMER_0, TIMER_matchReg0, TIME_1S, TIMER_stop_reset_interrupt);
	TIMER_enable(TIMER_0);
}

void handleKEY1() {
	S++;
	LED_Out(8);
	TIMER_setValue(TIMER_0, TIMER_matchReg0, TIME_1S, TIMER_stop_reset_interrupt);
	TIMER_enable(TIMER_0);
}

void handleKEY2() {
	N++;
	LED_Out(16);
	TIMER_setValue(TIMER_0, TIMER_matchReg0, TIME_1S, TIMER_stop_reset_interrupt);
	TIMER_enable(TIMER_0);
}

void handleRIT() {
	BTN_updateStatusAll();
	JOY_updateStatus(JOY_right);
}

void handleJOY(JOY_direction dir) {
	if (dir == JOY_right) {
		flag = 0;
		tot = stat_satisfaction(S, N, I, &PS, &PN, &PI);
		TIMER_setValue(TIMER_1, TIMER_matchReg0, 2*TIME_1S, TIMER_reset_interrupt);
		TIMER_enable(TIMER_1);
	}
	else if (dir == JOY_left)
		resetStats();
}

void startProgram() {	
	LED_init();
	init_RIT(TIME_50MS_RIT);
	resetStats();
	enable_RIT();
}
