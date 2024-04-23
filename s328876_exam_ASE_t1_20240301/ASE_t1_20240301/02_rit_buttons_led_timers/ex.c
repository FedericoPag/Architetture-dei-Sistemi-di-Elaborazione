#include "ex.h"
#include "led/led.h"
#include "timers/timers.h"
#include "RIT/RIT.h"
#include "buttons/buttons.h"

extern unsigned char check_fibonacci(unsigned char* VETT, unsigned char N, unsigned char M, unsigned char VAL, unsigned char BOUNDARY);

const unsigned char N = 8;
const unsigned char M = 14;
const unsigned char BOUNDARY = 2;

unsigned char VETT[N], VAL;
unsigned int isOn, started, pos, calc, discard;

void resetAll() {
	int i;
	started = 0;
	discard = 0;
	pos = 0;
	calc = 0;
	for (i=0;i<N;i++) VETT[i] = 0;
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

void handleTIMER1() {
	TIMER_disable(TIMER_0);
	LED_Out(0);
	if (pos < N) calc = 0;
	else if (pos == N) {
		isOn = 0;
		TIMER_setValue(TIMER_3, TIMER_matchReg0, 0.75*TIME_1S, TIMER_reset_interrupt);
		TIMER_enable(TIMER_3);
	}
}

void handleTIMER3 () {
	if (!isOn) {
		LED_Out(discard);
		isOn++;
	}
	else {
		LED_Out(0);
		isOn--;
	}
}

void handleKEY1() {
	unsigned int var=0;
	unsigned char flag=0;
	
	LED_Out(0);
	if (calc == 2) {
		TIMER_disable(TIMER_3);
		resetAll();
	}
	
	if (started) {
		var = TIMER_getCurrentCounter(TIMER_2);
		VAL = (var>>3) & 0xFF;
		
		if (pos==0 && VAL%2!=0) {
			discard++;
			LED_Out(255);
			return;
		}
		else if (pos>0 && VETT[pos-1]%2==0 && VAL%2==0) {
			discard++;
			LED_Out(255);
			return;
		}
		else if (pos>0 && VETT[pos-1]%2!=0 && VAL%2!=0) {
			discard++;
			LED_Out(255);
			return;
		}
		
		flag = check_fibonacci(VETT, N, M, VAL, BOUNDARY);
		
		if(flag) {
			calc = 1;
			pos++;
			TIMER_setValue(TIMER_0, TIMER_matchReg0, 0.245*TIME_1S, TIMER_reset_interrupt);
			TIMER_enable(TIMER_0);
			TIMER_setValue(TIMER_1, TIMER_matchReg0, 2*TIME_1S, TIMER_stop_reset_interrupt);
			TIMER_enable(TIMER_1);
		}
		else {
			LED_Out(255);
			discard++;
		}
	}
	else {
		isOn = 0;
		TIMER_setValue(TIMER_2, TIMER_matchReg0, 103*TIME_1S, TIMER_reset);
		TIMER_enable(TIMER_2);
		started = 1;
	}
}

void handleRIT() {
	if (calc!=1) BTN_updateStatus(BTN_key1);
}

void startProgram() {
	resetAll();

	LED_init();
	init_RIT(TIME_50MS_RIT);
	enable_RIT();
}
