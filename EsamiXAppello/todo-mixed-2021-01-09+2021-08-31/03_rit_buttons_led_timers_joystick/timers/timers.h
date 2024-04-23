#ifndef __TIMER_H
#define __TIMER_H

#include "../utils/NVIC.h"
#include "../utils/bool.h"
#include "../utils/power.h"
#include "lpc17xx.h"


#define TIME_100MS 2500000
#define TIME_1S 25000000

/**
 * enable if you would the timers to auto enable and disable power management
*/
//#define TIMER_AUTO_POWER_MANAGEMENT


typedef enum { TIMER_0, TIMER_1, TIMER_2, TIMER_3 } timer;

typedef enum {
	TIMER_nothing,
	TIMER_interrupt,
	TIMER_reset,
	TIMER_reset_interrupt,
	TIMER_stop,
	TIMER_stop_interrupt,
	TIMER_stop_reset,
	TIMER_stop_reset_interrupt
} timerCounterAction;

typedef enum { TIMER_matchReg0, TIMER_matchReg1, TIMER_matchReg2, TIMER_matchReg3 } matchRegister;

/*
	TIMER_enable
	---------------------------------------------------------------------
	Enables a timer, while also turning it on
	---------------------------------------------------------------------
	PARAMETERS:
		- t: the timer
*/
void TIMER_enable(timer t);


/*
	TIMER_disable
	---------------------------------------------------------------------
	Disables a timer, while also turning it off
	---------------------------------------------------------------------
	PARAMETERS:
		- t: the timer
*/
void TIMER_disable(timer t);


/*
	TIMER_resetNow
	---------------------------------------------------------------------
	Resets a timer
	---------------------------------------------------------------------
	PARAMETERS:
		- t: the timer
*/
void TIMER_resetNow(timer t);


/*
	TIMER_setValue
	---------------------------------------------------------------------
	Sets a value to a match register of a timer, selecting how the timer
	should behave when that value is reached
	---------------------------------------------------------------------
	PARAMETERS:
		- t: the timer
		- mr: which match register should be set
		- value: the value to be set
		- action: what to do when the counter is reached
*/
void TIMER_setValue(timer t, matchRegister mr, int value, timerCounterAction action);


/*
	TIMER_getCurrentCounter
	---------------------------------------------------------------------
	Returns the current value of a timer's counter
	---------------------------------------------------------------------
	PARAMETERS:
		- t: the timer to consider
	---------------------------------------------------------------------
	OUTPUT:
		- the current value of t's TC
*/
int TIMER_getCurrentCounter(timer t);


/*
	TIMER_setPrescaler
	---------------------------------------------------------------------
	Sets a given value to a timer's prescaler
	---------------------------------------------------------------------
	PARAMETERS:
		- t: the timer to be updated
		- value: the value to assign to the prescaler
*/
void TIMER_setPrescaler(timer t, int value);


/*
	TIMER_setInterruptPriority
	---------------------------------------------------------------------
	Sets a priority for a timer's interrupt
	---------------------------------------------------------------------
	PARAMETERS:
		- t: the timer to be affected
		- value: the priority to be set
*/
void TIMER_setInterruptPriority(timer t, int value);


#endif
