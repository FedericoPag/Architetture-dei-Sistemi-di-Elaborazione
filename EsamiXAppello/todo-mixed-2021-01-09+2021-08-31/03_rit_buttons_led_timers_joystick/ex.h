#ifndef __EX_H
#define __EX_H

#ifndef __JOYSTICK_H
#include "joystick/joystick.h"
#endif

void handleTIMER0(void);
void handleJOY(JOY_direction dir);
void handleRIT(void);
void startProgram(void);

#endif
