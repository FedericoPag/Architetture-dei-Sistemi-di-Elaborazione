#include "ex.h"
#include "led/led.h"
#include "timers/timers.h"
#include "buttons/buttons.h"
#include "joystick/joystick.h"
#include "RIT/RIT.h"

extern unsigned int compare (unsigned char VETT[], unsigned char VETT2[], const unsigned int N);

#define N 9

unsigned char VETT[N] = {1,1,1,2,0,2,1,3,2};
unsigned char VETT2[N];
unsigned int pos1, pos2, flag, isOn, time0;


void resetAll() {
	int i;
	pos1=0;
	pos2=0;
	flag = 0;
	isOn = 0;
	LED_Out(0);
	for(i=0;i<N;i++) VETT2[i]=0;
}

void doControl() {
	if (pos1 >= N) {
		flag = 1;
		time0 = 0;
		TIMER_enable(TIMER_1);
	}
	
	if (VETT[pos1]==1) {
		LED_Out(0);
		LED_On(1);
	}
	else if (VETT[pos1]==2) {
		LED_Out(0);
		LED_On(2);
	}
	else {
		pos1++;
		if (pos1<N) doControl();
	}
}

void doControlFinal() {
	int val = 0;
	val = compare(VETT, VETT2, N);
	LED_Out(val);	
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
	
	time0+=125;
	
	if (time0 >= 1000) {
		TIMER_disable(TIMER_0);
		LED_Out(0);
		doControl();
	}
}

void handleTIMER1() {
	if (!isOn) {
		LED_Out(255);
		isOn++;
	}
	else {
		LED_Out(0);
		isOn--;
	}
	
	time0+=125/2;
	
	if (time0 >= 3000) {
		TIMER_disable(TIMER_1);
		LED_Out(0);
		doControlFinal();
	}
}

void handleKEY1() {
	if (flag) return;
	VETT2[pos2++] = 1;
	pos1++;
	
	time0 = 0;
	TIMER_enable(TIMER_0);
	
}
	
void handleKEY2() {
	if (flag) return;
	VETT2[pos2++] = 2;
	pos1++;
	
	time0 = 0;
	TIMER_enable(TIMER_0);
}

void handleJOY() {
	resetAll();
	doControl();
}

void handleRIT() {
	BTN_updateStatusAll();
	JOY_updateStatus(JOY_up);
}

void startProgram() {
	resetAll();
	
	LED_init();
	JOY_init();
	TIMER_setValue(TIMER_0, TIMER_matchReg0, 0.125*TIME_1S, TIMER_reset_interrupt);
	TIMER_setValue(TIMER_1, TIMER_matchReg0, 0.125/2*TIME_1S, TIMER_reset_interrupt);
	init_RIT(TIME_50MS_RIT);
	enable_RIT();
	
	doControl();
}
