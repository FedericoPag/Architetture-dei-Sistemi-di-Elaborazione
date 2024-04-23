#include <stdio.h>

#include "LPC17xx.H"
#include "utils/power.h"
#include "program.h"


#ifdef SIMULATOR
extern uint8_t ScaleFlag;  // <- for the simulator
#endif

/*----------------------------------------------------------------------------
  Main Program
 *----------------------------------------------------------------------------*/
int main(void) {
	SystemInit();  // System Initialization (i.e., PLL)

	POW_setPowerMode(POW_sleep);
	
	startProgram();
	
	while(1) __ASM("wfi");
}
