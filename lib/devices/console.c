#include "devices/console.h"
#include "drivers/usart.h"

#include <stdarg.h>

dev *console;

const int _nums[] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B',
					'C', 'D', 'E', 'F'};

void _print_number(uint32_t num, uint8_t base) {
	if(num < base) {
		console->write(_nums[num]);
		return;
	}
	uint8_t index = num % base;
	_print_number(num / base, base);
	console->write(_nums[index]);
	return;
}

int console_init() {
	usart_init(BAUD_RATE);
	console = get_device(DEVNUM);
	print_debug("console_init", "Console initialized at %u bps\n", BAUD_RATE);
	return 0;
}

int printf(char *fmt, ...) {
	va_list args;
	int n = 0;

	asm volatile("cli");
	va_start(args, fmt);
	while(*fmt != '\0') {
		if(*fmt == '%') {
			fmt++;
			if(*fmt == '\0') break;
		
			switch(*fmt) {
				case '%':
					console->write(*fmt);
					break;
				case 'c':
					char c = (char)va_arg(args, int);
					console->write(c);
					break;
				case 's':
					char *s = va_arg(args, char*);
					while(*s != '\0') {
						console->write(*s);
						s++;
					}
					break;
				case 'd':
					int number = va_arg(args, int);
					if(number < 0) {
						console->write('-');
						number *= -1;
					}
					_print_number(number, 10);
					break;
				case 'b':
				case 'x':
				case 'u':
					uint32_t num = va_arg(args, uint32_t);
						if(*fmt == 'b') _print_number(num, 2);
						else if(*fmt == 'x') _print_number(num, 16);
						else if(*fmt == 'u') _print_number(num, 10);
					break;
				default:
					// Not supported; do nothing
					break;
			}
		} else {
			if(*fmt == '\n') {
				console->write('\r');
			}
			console->write(*fmt);
		}
		fmt++;
	}
	asm volatile("sei");

	va_end(args);
	return n;
}
