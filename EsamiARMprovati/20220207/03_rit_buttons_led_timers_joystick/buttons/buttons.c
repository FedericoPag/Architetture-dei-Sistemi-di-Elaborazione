#include "buttons.h"
#include "../program.h"

// insert your handlers here
void myINT0handler() {handleINT0();}
void myKEY1handler() {handleKEY1();}
void myKEY2handler() {handleKEY2();}

#ifdef _BUTTONS_DEBOUNCE

void myINT0releasedHandler() {}
void myKEY1releasedHandler() {}
void myKEY2releasedHandler() {}

#endif

// do not edit below
#ifdef _BUTTONS_ENABLE_RIT_ON_PRESS
#include "../RIT/RIT.h"

int press_count = 0;
#endif

pins BTN_pinConnection[3] = {P2d10, P2d11, P2d12};
IRQn_Type interrupts[3] = {EINT0_IRQn, EINT1_IRQn, EINT2_IRQn};

BTN_status BTN_currentStatus[3] = {BTN_release, BTN_release, BTN_release};
bool BTN_interruptEnabled[3] = {false, false, false};

#ifndef _BUTTONS_DEBOUNCE

void EINT0_IRQHandler(void) {
	myINT0handler();
	myNVIC_clearInterrupt(myNVIC_buttonINT0);
}

void EINT1_IRQHandler(void) {
	myKEY1handler();
	myNVIC_clearInterrupt(myNVIC_buttonKEY1);
}

void EINT2_IRQHandler(void) {
	myKEY2handler();
	myNVIC_clearInterrupt(myNVIC_buttonKEY2);
}

#else

void btnEnableRIT() {
#ifdef _BUTTONS_ENABLE_RIT_ON_PRESS
	press_count++;
	if(press_count == 1) {
		init_RIT(TIME_50MS_RIT);
		enable_RIT();
	}
#endif
}

void btnDisableRIT() {
#ifdef _BUTTONS_ENABLE_RIT_ON_PRESS
	press_count--;
	if(press_count == 0) { disable_RIT(); }
#endif
}

void EINT0_IRQHandler(void) {
#ifdef _BUTTONS_ENABLE_RIT_ON_PRESS
	// set pin as GPIO to be able to read it
	PINS_choose(BTN_pinConnection[BTN_int0], 0);
	BTN_interruptEnabled[BTN_int0] = false;
#endif
	btnEnableRIT();
	myNVIC_clearInterrupt(myNVIC_buttonINT0);
}

void EINT1_IRQHandler(void) {
#ifdef _BUTTONS_ENABLE_RIT_ON_PRESS
	// set pin as GPIO to be able to read it
	PINS_choose(BTN_pinConnection[BTN_key1], 0);
	BTN_interruptEnabled[BTN_key1] = false;
#endif
	btnEnableRIT();
	myNVIC_clearInterrupt(myNVIC_buttonKEY1);
}

void EINT2_IRQHandler(void) {
#ifdef _BUTTONS_ENABLE_RIT_ON_PRESS
	// set pin as GPIO to be able to read it
	PINS_choose(BTN_pinConnection[BTN_key2], 0);
	BTN_interruptEnabled[BTN_key2] = false;
#endif
	btnEnableRIT();
	myNVIC_clearInterrupt(myNVIC_buttonKEY2);
}

#endif

void BTN_enable(button btn, unsigned int priority, BTN_sensitivity sensitivity) {
	PINS_choose(BTN_pinConnection[btn], 1);
	PINS_setAsInput(BTN_pinConnection[btn]);
	BTN_interruptEnabled[btn] = true;

	LPC_SC->EXTMODE &= ~(1 << btn);
	LPC_SC->EXTMODE |= (sensitivity << btn);

	NVIC_SetPriority(interrupts[btn], priority);
	NVIC_EnableIRQ(interrupts[btn]);
}

#ifdef _BUTTONS_DEBOUNCE
void callDebouncedHandler(button btn) {
	switch(btn) {
		case BTN_int0: myINT0handler(); break;

		case BTN_key1: myKEY1handler(); break;

		case BTN_key2: myKEY2handler(); break;

		default: break;
	}
}

void callDebouncedReleasedHandler(button btn) {
	switch(btn) {
		case BTN_int0: myINT0releasedHandler(); break;

		case BTN_key1: myKEY1releasedHandler(); break;

		case BTN_key2: myKEY2releasedHandler(); break;

		default: break;
	}
}

BTN_status BTN_updateStatus(button btn) {
	if (BTN_interruptEnabled[btn]) {
		return BTN_currentStatus[btn];
	}
	if(!PINS_readGPIOvalue(BTN_pinConnection[btn])) {
		switch(BTN_currentStatus[btn]) {
			case BTN_release:
				BTN_currentStatus[btn] = BTN_press;
				callDebouncedHandler(btn);
				break;
			case BTN_press: BTN_currentStatus[btn] = BTN_longPress; break;
			default: break;
		}
	} else if(BTN_currentStatus[btn] != BTN_release) {
		BTN_currentStatus[btn] = BTN_release;
		callDebouncedReleasedHandler(btn);
#ifdef _BUTTONS_ENABLE_RIT_ON_PRESS
		btnDisableRIT();

		// re-set pin as interrupt-receiving
		PINS_choose(BTN_pinConnection[btn], 1);
		BTN_interruptEnabled[btn] = true;
#endif
	}
	return BTN_currentStatus[btn];
}

void BTN_updateStatusAll() {
	BTN_updateStatus(BTN_int0);
	BTN_updateStatus(BTN_key1);
	BTN_updateStatus(BTN_key2);
}
#endif
