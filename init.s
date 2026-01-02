.section .text

.global init
.extern main

.extern __data_load_start
.extern __data_load_end

.equ sdata, 0x0100

.global data_end

init:
	; Setup CRT
	; Set r1 to 0, as per avr C ABI
	eor r1, r1
	; Copy initialized data from flash to RAM
	; Load LMA start address into Z
	ldi r30, lo8(__data_load_start)
	ldi r31, hi8(__data_load_start)
	; Load LMA end address into Y for comparison
	ldi r28, lo8(__data_load_end)
	ldi r29, hi8(__data_load_end)
	; Load VMA start address into X to copy the data to
	ldi r26, lo8(sdata)
	ldi r27, hi8(sdata)
_copy_data:
	; Check if Z >= Y
	cpc r30, r28
	cpc r31, r29
	brge _call_main
	; Load the data from flash, copy to RAM and increment addresses
	lpm r0, Z+
	st X+, r0
	; Continue with the routine
	jmp _copy_data

	; TODO: Zero out bss
	; Call main
_call_main:
	sts data_end, r26
	sts data_end+1, r27
	call main
	; Infinite jmp
soft_halt:
	jmp soft_halt

.section .data
data_end:
	.byte 2
