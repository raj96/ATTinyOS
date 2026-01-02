#ifndef USART_H
#define USART_H

#include "sys.h"
#include <stdint.h>

#define CALC_UBRR_VAL(baud)	(SYS_CLK/(16*baud))-1

// USART register addresses
#define UDR		GET_VADDR(0xC6, uint8_t)
#define UBRRH	GET_VADDR(0xC5, uint8_t)
#define UBRRL	GET_VADDR(0xC4, uint8_t)
#define UCSRC	GET_VADDR(0xC2, uint8_t)
#define UCSRB	GET_VADDR(0xC1, uint8_t)
#define UCSRA	GET_VADDR(0xC0, uint8_t)

// USART register bits
// UCSRA:
#define RXC		7
#define TXC		6
#define UDRE	5
#define FE		4
#define DOR		3
#define UPE		2
#define U2X		1
#define MPCM	0
// UCSRB:
#define RXCIE	7
#define TXCIE	6
#define UDRIE	5
#define RXE		4
#define TXE		3
#define UCSZ2	2
#define RXB8	1
#define TXB8	0
//UCSRC:
#define UMSEL1	7
#define UMSEL0	6
#define UPM1	5
#define UPM0	4
#define USBS	3
#define UCSZ1	2
#define UCSZ0	1
#define UCPOL	0


void usart_init(long int);
uint8_t usart_read();
int usart_write(uint8_t);

#endif
