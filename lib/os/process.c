#include "os/process.h"
#include "drivers/timer0.h"
#include "drivers/timer_constants.h"

#include "devices/console.h"

// Defined in init.s
extern uint16_t data_end;

// Defined in isr_proc_switch.s
extern void load_first_process();
extern void mark_inactive();

pcb_t processes[PROCESS_NUM];
uint8_t current_pid;

const uint8_t QUEUED = 0;
const uint8_t RUNNING = 1;
const uint8_t INACTIVE = 2;

// TODO: Make the process use the whole stack, that is start the use of stack
// for processes from 0x8ff
void proc_init() {
	current_pid = 0;
	uint16_t sp = 0x8ff;
	print_debug("proc_init", "SP for processes begin: %x\n", sp);
	for(uint8_t i = 0; i < PROCESS_NUM; i++) {
		*(uint8_t *)sp = (uint16_t)mark_inactive & 0xff;
		*(uint8_t *)(sp-1) = (uint8_t)((uint16_t)mark_inactive >> 8);

		processes[i].frame.spl = (sp-2) & 0xff;
		processes[i].frame.sph = (sp-2) >> 8;
		processes[i].state = INACTIVE;
		for(uint8_t j = 0; j < 31; j++) processes[i].frame.r[j] = 0;	
		sp -= STACK_SZ_PER_PROCESS;
	}
}

void proc_add(void(*task)(void)) {
	uint8_t i = 0;
	while(i < PROCESS_NUM && processes[i].state != INACTIVE) i++;
	if(i >= PROCESS_NUM) {
		print_debug("proc_add", "Process queue full\n");
	} else {
		uint16_t pc = (uint16_t)task;
		print_debug("proc_add", "P%d PC - 0x%x\n", i, pc);
		processes[i].frame.pcl = pc & 0xff;
		processes[i].frame.pch = pc >> 8;
		processes[i].state = QUEUED;
		print_debug("proc_add", "Process queued at %d - 0x%x\n", i, 
						&processes[i]);
	}
}

void proc_run_scheduler() {
	// Set timer 0 at 256 prescaler as the process switch interrupt		
	timer0_set_psc(TIMER_PSC_256);
	timer0_enable_ovf_intr();

	// Run the first task, this executes `reti` and hence enables
	// interrupts globally
	load_first_process();	

	// Loop forever in case the task returns before 
	// TODO: Make the MCU sleep
	while(1);
}

