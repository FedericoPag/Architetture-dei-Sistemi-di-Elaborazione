#include "timers.h"
#include "../program.h"

// define here your timer handlers
void myTimer0handler() {handleTIMER0();}
void myTimer1handler() {handleTIMER1();}
void myTimer2handler() {handleTIMER2();}
void myTimer3handler() {}


// please do not edit these
void TIMER0_IRQHandler(void) {
	myNVIC_clearInterrupt(myNVIC_timer0);
	myTimer0handler();
}

void TIMER1_IRQHandler(void) {
	myNVIC_clearInterrupt(myNVIC_timer1);
	myTimer1handler();
}

void TIMER2_IRQHandler(void) {
	myNVIC_clearInterrupt(myNVIC_timer2);
	myTimer2handler();
}

void TIMER3_IRQHandler(void) {
	myNVIC_clearInterrupt(myNVIC_timer3);
	myTimer3handler();
}


LPC_TIM_TypeDef* timers[4] = {LPC_TIM0, LPC_TIM1, LPC_TIM2, LPC_TIM3};
POW_peripheral powerIDs[4] = {POW_timer0, POW_timer1, POW_timer2, POW_timer3};
IRQn_Type interruptIDs[4] = {TIMER0_IRQn, TIMER1_IRQn, TIMER2_IRQn, TIMER3_IRQn};


void TIMER_enable(timer t) {
#ifdef TIMER_AUTO_POWER_MANAGEMENT
	POW_setPeripheralOn(powerIDs[t]);
#endif
	timers[t]->TCR = 1;
}


void TIMER_disable(timer t) {
	if(!POW_isPeripheralOn(powerIDs[t])) return;
	timers[t]->TCR = 0;
#ifdef TIMER_AUTO_POWER_MANAGEMENT
	POW_setPeripheralOff(powerIDs[t]);
#endif
}


void TIMER_resetNow(timer t) {
	timers[t]->TC = 0;
}


void TIMER_setValue(timer t, matchRegister mr, int value, timerCounterAction action) {
	LPC_TIM_TypeDef* timerStructPtr = timers[t];
#ifdef TIMER_AUTO_POWER_MANAGEMENT
	POW_setPeripheralOn(powerIDs[t]);
#endif
	switch(mr) {
		case TIMER_matchReg0: timerStructPtr->MR0 = value; break;
		case TIMER_matchReg1: timerStructPtr->MR1 = value; break;
		case TIMER_matchReg2: timerStructPtr->MR2 = value; break;
		case TIMER_matchReg3: timerStructPtr->MR3 = value; break;
	}

	timerStructPtr->MCR &= ~(7 << (mr * 3));
	timerStructPtr->MCR |= (action << (mr * 3));

	NVIC_EnableIRQ(interruptIDs[t]);
}


int TIMER_getCurrentCounter(timer t) {
	return timers[t]->TC;
}


void TIMER_setPrescaler(timer t, int value) {
	timers[t]->PR = value;
}


void TIMER_setInterruptPriority(timer t, int value) {
	NVIC_SetPriority((IRQn_Type)(TIMER0_IRQn + t), value);
}
