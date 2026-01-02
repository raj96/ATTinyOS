.include "os/proc_constants.h"

.section .text
.global ISR_proc_switch
.global load_first_process
.global mark_inactive

.extern processes
.extern current_pid

.equ PCB_SIZE, 37	; For offset calculation check os/process.h 	
.equ SREG_OFFSET, 31
.equ PCL_OFFSET, 32
.equ PCH_OFFSET, 33
.equ SPL_OFFSET, 34
.equ SPH_OFFSET, 35

.equ PROCESS_NUM, 2

.equ __SREG__, 0x3f
.equ __SPL__, 0x3d
.equ __SPH__, 0x3e

ISR_proc_switch:
	;; Current stack content
	;; [Current Process PCH]
	;; [Current Process PCL]
	; Save to the context frame of the current PID's PCB
	
	; Can use r1 as it's the zero register as per AVR ABI
	; Push SREG, so consequent actions don't change the status values
	in r1, __SREG__
	push r1

	; Push Z to use it as an index register
	push r30
	push r31
	;; Current stack content
	;; [Current Process ZH]
	;; [Current Process ZL]
	;; [Current Process SREG]
	;; [Current Process PCH]
	;; [Current Process PCL]
	

	ldi r30, lo8(current_pid)
	ldi r31, hi8(current_pid)
	; Load current_pid value in r1
	ld r1, Z
	
	; Calculate the offset of the current process's in the PCB array
	ldi r30, lo8(processes)
	ldi r31, hi8(processes)
calc_offset:
	dec r1
	brmi check_if_inactive 
	adiw r30, PCB_SIZE
	jmp calc_offset
check_if_inactive:
	push r16
	ldi r16, 2
	ldd r1, Z+36
	cp r1, r16
	breq load_next_queued
	pop r16
store_frame:
	st Z+, r0
	st Z+, r2
	st Z+, r3
	st Z+, r4
	st Z+, r5
	st Z+, r6
	st Z+, r7
	st Z+, r8
	st Z+, r9
	st Z+, r10
	st Z+, r11
	st Z+, r12
	st Z+, r13
	st Z+, r14
	st Z+, r15
	st Z+, r16
	st Z+, r17
	st Z+, r18
	st Z+, r19
	st Z+, r20
	st Z+, r21
	st Z+, r22
	st Z+, r23
	st Z+, r24
	st Z+, r25
	st Z+, r26
	st Z+, r27
	st Z+, r28
	st Z+, r29
	; Z already contains the pointer to the PCB, cannot overwrite ZL(r30) and
	; ZH(r31)
	pop r1	; Pop ZH
	pop r0	; Pop ZL
	st Z+, r0
	st Z+, r1

	;; Current stack content
	;; [Current Process SREG]
	;; [Current Process PCH]
	;; [Current Process PCL]
	pop r0	; Pop SREG
	st Z+, r0
	
	;; Current stack content
	;; [Current Process PCH]
	;; [Current Process PCL]
	pop r1	; Pop PCH
	pop r0	; Pop PCL
	st Z+, r0
	st Z+, r1	

	;; Now the stack pointer points at the current process's SP
	in r1, __SPH__
	in r0, __SPL__
	st Z+, r0
	st Z+, r1

	; Set the state of the process to QUEUED (0)
	eor r1, r1
	st Z, r1

load_next_queued:
	; Increment current_pid with bounds check (PROCESS_NUM)
	; and check for the process with QUEUED as it's state
	ldi r16, PROCESS_NUM
	ldi r28, lo8(current_pid)
	ldi r29, hi8(current_pid)
	ldi r30, lo8(processes)
	ldi r31, hi8(processes)
	; Load current_pid in r1
	ld r1, Y
	ld r2, Y
	; Increment Y to match the index of current_pid
inc_processes:
	dec r2
	brmi check_for_queued_proc
	adiw r30, PCB_SIZE
	jmp inc_processes
check_for_queued_proc:
	inc r1
	; Compare with PROCESS_NUM
	cp r1, r16
	brlt inc_and_check
	eor r1, r1	; Set current_pid to 0 if current_pid >= PROCESS_NUM
	; Reset processes index to 0 as well
	ldi r30, lo8(processes)
	ldi r31, hi8(processes)
	jmp check_pcb_state
inc_and_check:
	; Check if the state of the process is QUEUED
	adiw r30, PCB_SIZE
check_pcb_state:
	ldd r2, Z+36
	tst r2
	brne check_for_queued_proc

	; Store current_pid
	st Y, r1
	
	; Load the context frame of the new PCB
load_context:
	; Restore SP
	ldd r1, Z+SPL_OFFSET
	ldd r0, Z+SPH_OFFSET
	out __SPL__, r1
	out __SPH__, r0
	
	; Load the PC from frame and push it to the stack
	ldd r1, Z+PCL_OFFSET
	ldd r0, Z+PCH_OFFSET
	push r1
	push r0

	; Push a 0 for the zero register (r1)
	eor r1, r1
	push r1

	; Load the SREG from frame and push it to the stack
	ldd r0, Z+SREG_OFFSET
	push r0

	;; Current stack content
	;; [New process's SREG]
	;; [0]
	;; [New process's PCH]
	;; [New process's PCL]

	; Load the registers from frame
	ld r0, Z+
	; r1 is the zero register as per AVR ABI
	ld r2, Z+
	ld r3, Z+
	ld r4, Z+
	ld r5, Z+
	ld r6, Z+
	ld r7, Z+
	ld r8, Z+
	ld r9, Z+
	ld r10, Z+
	ld r11, Z+
	ld r12, Z+
	ld r13, Z+
	ld r14, Z+
	ld r15, Z+
	ld r16, Z+
	ld r17, Z+
	ld r18, Z+
	ld r19, Z+
	ld r20, Z+
	ld r21, Z+
	ld r22, Z+
	ld r23, Z+
	ld r24, Z+
	ld r25, Z+
	ld r26, Z+
	ld r27, Z+
	ld r28, Z+
	ld r29, Z+

	; Since Z is r30:r31, it has to be handled separately
	ld r1, Z+
	push r1
	ld r1, Z+
	push r1
	;; Current stack content
	;; [New process's ZH(r31)]
	;; [New process's ZL(r30)]
	;; [New process's SREG]
	;; [0]
	;; [New process's PCH]
	;; [New process's PCL]
	eor r1, r1
	inc r1
	; Set the process state to running
	; Current Z points to the sreg inside PCB, so +5 will point to state
	; See definition of pcb_t in process.h
	std Z+5, r1

	; Pop r30 and r31
	pop r31
	pop r30	

	pop r1
	out __SREG__, r1

	pop r1

	;; Current stack content
	;; [New process's PCH]
	;; [New process's PCL]

	; Jump to the loaded PC
	;sei
	reti

load_first_process:
	ldi r30, lo8(processes)
	ldi r31, hi8(processes)
	eor r1, r1
	jmp load_context

mark_inactive:
	; This routine is the return address for all the processes
	; it makes sure that the currently running process is marked 
	; INACTIVE upon completion
	; TODO

	; Load value of current_pid in r1
	ldi r28, lo8(current_pid)
	ldi r29, hi8(current_pid)
	ld r1, Y

	; Load address of processes in Z
	ldi r30, lo8(processes)
	ldi r31, hi8(processes)

	; Jump to `current_pid`th index in `processes`
jump_to_index:
	dec r1
	brmi mark
	adiw Z, PCB_SIZE
	jmp jump_to_index

mark:
	ldi r16, 2 ; INACTIVE is 2
	std Z+36, r16

	jmp .-4
