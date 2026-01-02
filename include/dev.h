#ifndef DEV_H
#define DEV_H

#define MAX_DEV	16

#define DEV_CONSOLE	0	// Init in devices/usart.h

#include <stdint.h>

typedef struct {
	char accquired:1;
	char pid:4;
	char rsvd:3;
} dev_state;

typedef struct {
	uint8_t (*read)();
	int (*write)(uint8_t);
	dev_state state;
} dev;

extern dev _devices[];

dev* get_device(int);
int lock_device(int);
int unlock_device(int);

#endif
