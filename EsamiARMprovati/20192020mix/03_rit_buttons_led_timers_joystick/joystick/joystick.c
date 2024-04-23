#include "joystick.h"
#include "../ex.h"

#include "../utils/pinConnections.h"
#include "lpc17xx.h"

pins pinConnection[5] = {P1d29, P1d26, P1d27, P1d28, P1d25};
JOY_status status[5] = {JOY_release, JOY_release, JOY_release, JOY_release, JOY_release};

#ifdef _JOY_WITH_RIT

// insert your handler here
void JOY_handler(JOY_direction dir) {}

// insert your handler here
void JOY_released_handler(JOY_direction dir) {
	if (dir == JOY_down) handleJOY();
}

void JOY_RIThandler(void) {
	JOY_updateStatus(JOY_up);
	JOY_updateStatus(JOY_down);
	JOY_updateStatus(JOY_left);
	JOY_updateStatus(JOY_right);
	JOY_updateStatus(JOY_centerPress);
}

#endif

JOY_status JOY_updateStatus(JOY_direction dir) {
	if(!PINS_readGPIOvalue(pinConnection[dir])) {
		switch(status[dir]) {
			case JOY_release:
				status[dir] = JOY_press;
				#ifdef _JOY_WITH_RIT
				JOY_handler(dir);
				#endif
				break;
			case JOY_press:
				status[dir] = JOY_longPress;
				break;
			default:
				break;
		}
	} else if(status[dir] != JOY_release) {
		status[dir] = JOY_release;
		#ifdef _JOY_WITH_RIT
		JOY_released_handler(dir);
		#endif
	}
	return status[dir];
}

void JOY_init(void) {
	int dir;
	for(dir = 0; dir < 5; dir++) {
		PINS_choose(pinConnection[dir], 0);
		PINS_setAsInput(pinConnection[dir]);
	}
}
