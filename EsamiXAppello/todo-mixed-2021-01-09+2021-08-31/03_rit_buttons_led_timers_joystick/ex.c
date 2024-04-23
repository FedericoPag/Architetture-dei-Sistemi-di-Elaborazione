#include "ex.h"
#include "led/led.h"
#include "timers/timers.h"
#include "RIT/RIT.h"

extern int count_negative_and_odd(int* VETT, unsigned int n);

#define N 5

int VETT[N];
int VAR1, pos, isOn, time0;

void resetAll() {
	int i;
	VAR1 = 0;
	pos = 0;
	for(i=0; i<N; i++) VETT[i] = 0;
}

void handleTIMER0() {
	time0++;
	if (!isOn && time0>=13) {
		LED_Out(128);
		isOn++;
		time0=0;
	}
	else if (isOn && time0>=9) {
		LED_Out(0);
		isOn--;
		time0=0;
	}
}

void handleJOY(JOY_direction dir) {
	int val=0;
	
	if (dir == JOY_up) VAR1+= 11;
	else if (dir == JOY_down) VAR1-=8;
	else if (dir == JOY_centerPress) {
		VETT[pos++] = VAR1;
		VAR1 = 0;
		if (pos == N) {
			TIMER_disable(TIMER_0);
			LED_Out(0);
			isOn=0;
			
			val = count_negative_and_odd(VETT, N);
			if (val == 0) {
				time0=0;
				TIMER_setValue(TIMER_0, TIMER_matchReg0, 0.1*TIME_1S, TIMER_reset_interrupt);
				TIMER_enable(TIMER_0);
			}
			else {
				LED_Out(val);
				LED_Off(8);
			}
			
			resetAll();
		}
	}
}

void handleRIT() {
	JOY_updateStatus(JOY_down);
	JOY_updateStatus(JOY_up);
	JOY_updateStatus(JOY_centerPress);
}

void startProgram() {
	resetAll();
	isOn=0;
	
	LED_init();
	JOY_init();
	init_RIT(TIME_50MS_RIT);
	enable_RIT();
}
