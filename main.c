#include "devices/console.h"
#include "drivers/timer0.h"
#include "drivers/timer_constants.h"
#include "os/process.h"

#include "sys.h"

void task1() {
		for (int i = 0; i < 10; i++) {
			for(volatile int j = 0; j < 6550; j++);
			printf("Task 0 active\n");
		}
}

void task2() {
		for (int i = 0; i < 10; i++) {
			for(volatile int j = 0; j < 655; j++);
			printf("Task 1 active\n");
		}
}

void task3(){}

int main() {
	console_init();
	proc_init();
	
	proc_add(task1);
	proc_add(task2);
	proc_add(task3);

	proc_run_scheduler();
	
	return 0;
}
