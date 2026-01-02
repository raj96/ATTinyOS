#include "drivers/usart.h"
#include "dev.h"

#include <stdint.h>

uint8_t usart_read() {
	return 0;
}

int usart_write(uint8_t value) {
	UDR = value;
	asm volatile("nop");
	return (UCSRA >> TXC) & 0x1;
}

void usart_init(long int baud_rate) {
	// Set the baud rate
	uint16_t ubrr = CALC_UBRR_VAL(baud_rate);
	UBRRL = ubrr;
	UBRRH = ubrr >> 8;

	// Set character size to 8 bit
	UCSRC = (1 << UCSZ1) | (1 << UCSZ0);

	// Enable transmitter
	UCSRB = (1 << TXE);

	// Clear Transmit Clear bit
	UCSRA = (1 << TXC);

	_devices[DEV_CONSOLE] = (dev){
		.read = usart_read,
		.write = usart_write
	};
}
