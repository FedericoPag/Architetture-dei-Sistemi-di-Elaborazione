#include "ex.h"
#include "led/led.h"
#include "timers/timers.h"
#include "joystick/joystick.h"
#include "buttons/buttons.h"
#include "RIT/RIT.h"

extern unsigned int count_bits_to_1(unsigned int VAR1);

unsigned int VAR1;
unsigned int passed, isOn=0;

void resetAll() {
	VAR1 = 9;
	passed = 0;
}

void handleTIMER0() {
	if(!isOn) {
		LED_Out(255);
		isOn++;
	}
	else {
		LED_Out(0);
		isOn--;
	}
}

void handleINT0() {
	VAR1 /= 4;
}

void handleKEY2() {
	unsigned int val = TIMER_getCurrentCounter(TIMER_3);
	VAR1+=val;
}

void handleJOY() {
	unsigned int val = 0;
	
	if (passed>=3000) {
		TIMER_disable(TIMER_0);
		val = count_bits_to_1(VAR1);
		if (val<=3) LED_Out(0);
		else if (val>=4 && val<=11) {
			LED_Out(0);
			LED_On(val);
		}
		else if (val>=12 && val<=31) {
			TIMER_setValue(TIMER_0, TIMER_matchReg0, 0.6*TIME_1S, TIMER_reset_interrupt);
			TIMER_enable(TIMER_0);
		}
		resetAll();
	}
	else passed = 0;
}

void handleRIT() {
	BTN_updateStatusAll();
	if (JOY_updateStatus(JOY_down) != JOY_release) passed += 50;
}

void startProgram() {
	resetAll();
	
	LED_init();
	JOY_init();
	TIMER_setValue(TIMER_3, TIMER_matchReg0, TIME_1S*1.3*60, TIMER_reset);
	TIMER_enable(TIMER_3);
	init_RIT(TIME_50MS_RIT);
	enable_RIT();
	
}
