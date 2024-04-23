#ifndef __PROGRAM_H
#define __PROGRAM_H

#include "LPC17xx.h"

void handleRIT(void);
void handleTimer3(void);
void handleTimer0 (void);
void handleBTNkey1_release(void);
void startProgram(void);

#endif
