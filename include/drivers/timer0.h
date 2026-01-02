#ifndef TIMER0_H
#define TIMER0_H

#include "sys.h"
#include <stdint.h>

// Timer 0 registers
#define TCCR0A	GET_VADDR(0x44, uint8_t)
#define TCCR0B	GET_VADDR(0x45, uint8_t)
#define TCNT0	GET_VADDR(0x46, uint8_t)
#define OCR0A	GET_VADDR(0x47, uint8_t)
#define OCR0B	GET_VADDR(0x48, uint8_t)
#define TIMSK0	GET_VADDR(0x6E, uint8_t)
#define TIFR0	GET_VADDR(0x35, uint8_t)

// Timer 0 register bits
// TCCR0A:
#define COM0A1	7
#define COM0A0	6
#define COM0B1	5
#define COM0B0	4
#define WGM01	1
#define WGM00	0

// TCCR0B:
#define FOC0A	7
#define FOC0B	6
#define WGM02	3
#define CS02	2
#define CS01	1
#define CS00	0

// TIMSK0:
#define OCIE0B	2
#define OCIE0A	1
#define TOIE0	0

// TIFR0:
#define OCF0B	2
#define OCF0A	1
#define TOV0	0

void timer0_set_compA_mode(int mode);
void timer0_set_compB_mode(int mode);
void timer0_set_counter_mode(int wgm);
void timer0_set_psc(int psc);
void timer0_enable_ovf_intr();
void timer0_enable_compA_intr();
void timer0_enable_compB_intr();

#endif
