.section .vectors

.extern init
.extern ISR_proc_switch

vectors:
	jmp init	; RESET
	jmp init	; INT0
	jmp init	; INT1
	jmp init	; PCINT0
	jmp init	; PCINT1
	jmp init	; PCINT2
	jmp init	; WDT
	jmp init	; TIMER2 COMPA
	jmp init	; TIMER2 COMPB
	jmp init	; TIMER2 OVF
	jmp init	; TIMER1 CAPT
	jmp init	; TIMER1 COMPA
	jmp init	; TIMER1 COMPB
	jmp init	; TIMER1 OVF
	jmp init	; TIMER0 COMPA
	jmp init	; TIMER0 COMPB
	jmp ISR_proc_switch	; TIMER0 OVF
	jmp init	; SPI, STC
	jmp init	; USART, RX
	jmp init	; USART, UDRE
	jmp init	; USART, TX
	jmp init	; ADC
	jmp init	; EE READY
	jmp init	; ANALOG COMP
	jmp init	; TWI
	jmp init	; SPM READY
