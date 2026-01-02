#/* Running 8 bit timer at 16 Mhz with 1024 prescaler
#The timer runs at 16 Mhz / 1024 = 15625 Hz (15.625 Khz)
#To count till 256 the timer takes (256/15625) seconds = 0.016384 seconds OR
#16384 microseconds

#CPU running at 16 Mhz will pass how many ticks in 16384 microseconds
#1 second = 16M ticks
#1000000 microseconds = 16000000 ticks
#1 microsecond = 16000000/1000000 ticks
#1 microsecond = 16 ticks
#16384 microseconds = 16 * 16384 = 262144 ticks
#*/

#include <stdio.h>

#define CPU_CLK				16000000
#define TIMER_RESOLUTION	8
#define TIMER_MAX			1 << TIMER_RESOLUTION

#int main() {
#	int prescaler;
#	printf("Enter prescaler value: ");
#	scanf("%d", &prescaler);
#
#	float time_taken = TIMER_MAX / (CPU_CLK / prescaler);
#	printf("Time slice: %f seconds\n", time_taken);
#
#	float cpu_ticks = CPU_CLK * time_taken;
#	printf("CPU Ticks: %f\n", cpu_ticks);
#
#	return 0;
#}

CPU_CLK_HZ = 16_000_000
TIMER_RESOLUTION = 8
TIMER_MAX = 1 << TIMER_RESOLUTION

prescaler = int(input("Enter prescaler value: "))
time_taken = TIMER_MAX / (CPU_CLK_HZ / prescaler)
print(f"Time slice {time_taken} seconds")

cpu_ticks = CPU_CLK_HZ * time_taken
print(f"CPU ticks: {cpu_ticks}")

