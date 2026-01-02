#ifndef PROCESS_H
#define PROCESS_H

#include <stdint.h>
#include "os/proc_constants.h"

// Context frame for each process
typedef struct __attribute__((packed)) {
	uint8_t r[31];
	uint8_t sreg;
	uint8_t pcl, pch;
	uint8_t spl, sph;
} ctxt_frame_t;

// Process states
extern const uint8_t QUEUED;
extern const uint8_t RUNNING;
extern const uint8_t INACTIVE;

// Process control block
// Size:	31(r) + 1(pcl) + 1(pch) + 1(spl) + 1(sph) + 1(sreg) + 
//			1(state) = 37 bytes
// After allocating stack for each process 37 + STACK_PER_PROCESS bytes
// 37 + 64 = 101 bytes
// TODO: Move PCB into program memory
typedef struct {
	ctxt_frame_t frame;
	uint8_t state;
} pcb_t;

extern pcb_t processes[];

void proc_init();
void proc_add(void(*)(void));
void proc_run_scheduler();

#endif
