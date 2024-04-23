#ifndef __PROGRAM_H
#define __PROGRAM_H

#include "LPC17xx.h"
#ifndef __JOYSTICK_H
	#include "joystick/joystick.h"
#endif

void handleTIMER0(void);
void handleTIMER1(void);
void handleTIMER2(void);
void handleINT0(void);
void handleKEY1(void);
void handleKEY2(void);
void handleRIT(void);
void handleJOY(JOY_direction dir);
void startProgram(void);

#endif
