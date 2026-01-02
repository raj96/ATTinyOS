#include "drivers/timer0.h"
#include "drivers/timer_constants.h"

#ifdef DEBUG
#include "devices/console.h"
#endif

void timer0_set_compA_mode(int mode) {

}

void timer0_set_compB_mode(int mode) {

}

void timer0_set_counter_mode(int wgm) {
	int w[3] = { wgm & 0x1, (wgm >> 1) & 0x1, (wgm >> 2) & 0x1 };
	TCCR0A |= (w[1] << WGM01) | (w[0] << WGM00);
	TCCR0B |= (w[2] << WGM02);
}

void timer0_set_psc(int psc) {
	int p[3] = { psc & 0x1, (psc >> 1) & 0x1, (psc >> 2) & 0x1 };
	TCCR0B |= (p[2] << CS02) | (p[1] << CS01) | (p[0] << CS00);
}

void timer0_enable_ovf_intr() {
	TIMSK0 |= (1 << TOIE0);
}

void timer0_enable_compA_intr() {
	TIMSK0 |= (1 << OCIE0A);
}

void timer0_enable_compB_intr() {
	TIMSK0 |= (1 << OCIE0B);
}

