#ifndef CONSOLE_H
#define CONSOLE_H

#include "dev.h"

#define BAUD_RATE 115200
#define DEVNUM DEV_CONSOLE

int console_init();
int printf(char *fmt, ...);
int scanf(char *fmt, ...);

#ifdef DEBUG
	#define print_debug(header, msg, ...) printf(msg, ##__VA_ARGS__)
#else 
	#define print_debug(header, msg, ...) ((void)0)
#endif

#endif
