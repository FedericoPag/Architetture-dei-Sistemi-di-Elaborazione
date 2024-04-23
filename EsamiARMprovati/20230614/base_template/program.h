#ifndef __PROGRAM_H
#define __PROGRAM_H

#include "lpc17xx.h"
#define N 127

void handleRIT(void);
void handleTIMER0(void);
void handleINT0(void);
void handleKEY1(void);
void startProgram(void);

#endif
