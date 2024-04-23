#include "ex.h"
#include "led/led.h"
#include "timers/timers.h"
#include "RIT/RIT.h"
#include "buttons/buttons.h"


extern int find_best_3 (char DATA_IN[], int N, char BEST_3[]);

#define N 6

extern char DATA_IN[N];
extern char BEST_3[3];
int variable;

void resetAll() {
	int i;
	
	for (i=0; i<3; i++) BEST_3[i] = 0;
}

void handleTIMER2() {
	variable++;
	if (variable == 3) variable = 0;
	
	LED_Out(BEST_3[variable]);
}

void handleKEY1() {
	find_best_3(DATA_IN, N, BEST_3);
	variable = -1;
	TIMER_setValue(TIMER_2, TIMER_matchReg0, TIME_1S*0.8, TIMER_reset_interrupt);
	TIMER_enable(TIMER_2);
}

void handleRIT() {
	BTN_updateStatus(BTN_key1);
}

void startProgram() {
    resetAll();

    LED_init();
    init_RIT(TIME_50MS_RIT);
    enable_RIT();
}
