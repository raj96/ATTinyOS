#include <stddef.h>

#include "dev.h"


// Initialization of each device is handled by it's own driver
// conventionaly in the <dev>_init() function
dev _devices[MAX_DEV];

dev* get_device(int devnum) {
	if(devnum < MAX_DEV) {
		return &_devices[devnum];
	}
	return NULL;
}

int lock_device(int devnum) {
	if(devnum < MAX_DEV) {
		if(!_devices[devnum].state.accquired) {
			// TODO: Store current PID
			_devices[devnum].state.accquired = 1;
			return 1;
		}
	}
	return 0;
}

int unlock_device(int devnum) {
	if(devnum < MAX_DEV) {
		if(_devices[devnum].state.accquired) {
			// TODO: Check if the PID in state is the same for the process
			// trying to unlock the device
			_devices[devnum].state.accquired = 0;
		}
	}
	return 0;
}

