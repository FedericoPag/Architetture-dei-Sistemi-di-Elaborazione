#include "ex.h"
#include "timers/timers.h"
#include "led/led.h"
#include "buttons/buttons.h"
#include "RIT/RIT.h"

#define N 6

extern unsigned char contatore_inrange(unsigned int VETT[], const unsigned int num);

unsigned int VETT[N];
unsigned int VAR;
int flag, isOn, pos;
char res;
int verify5s;

void resetValues() {
	int i;
	flag = 0;
	isOn = 0;
	res = 0;
	verify5s = 0;
	pos = 0;
	VAR = 0;
	for(i=0; i<N; i++)
		VETT[i] = 0;
}

char calcValue(int val) {
	res = (((val>>24)&0xFF) | ((val>>16)&0xFF)) ^ (((val>>8)&0xFF) & (val&0xFF));
	return res;
}

void handle_Timer0() {
	VAR++;
}

void handle_Timer1() {
	if (flag == 2) {
		LED_Out(0);
		resetValues();
		return;
	}
	
	if (!isOn) {
		LED_OutReversed(res);
		isOn=1;
	}
	else {
		LED_OutReversed(~res);
		isOn=0;
	}
}

void handle_KEY1() {
	if(flag != 0) return;
	flag = 1;
	VAR=0;
	TIMER_disable(TIMER_1);
	LED_Out(0);
	TIMER_setValue(TIMER_0, TIMER_matchReg0, 0.01*TIME_1S, TIMER_reset_interrupt);
	TIMER_enable(TIMER_0);
}

void handle_KEY2() {
	if (flag != 1) return;
	flag = 0;
	TIMER_disable(TIMER_0);
	res = calcValue(VAR); 	
	TIMER_setValue(TIMER_1, TIMER_matchReg0, 0.06*TIME_1S, TIMER_reset_interrupt);
	TIMER_enable(TIMER_1);
}

void handle_RIT() {
	char val=0;
	
	if (flag == 2) return; 
	BTN_updateStatus(BTN_key1);
	BTN_updateStatus(BTN_key2);
	
	verify5s+=50;
	
	if(verify5s == 5000) {
		VETT[pos++] = VAR;
		verify5s = 0;
		if (pos == N) {
			flag = 2;
			if (flag == 1) TIMER_disable(TIMER_0);
			val = contatore_inrange(VETT, N);
			LED_Out(val);
			TIMER_setValue(TIMER_1, TIMER_matchReg0, 6*TIME_1S, TIMER_stop_reset_interrupt);
			TIMER_enable(TIMER_1);
		}
	}	
}

void startProgram() {
	resetValues();
	
	LED_init();
	init_RIT(TIME_50MS_RIT);
	enable_RIT();
}
