PROJECT=cpos
CC=avr-gcc
IFLAGS=-Iinclude
CFLAGS=-g -Os -mmcu=atmega328p -nostartfiles -nostdlib -ffreestanding -std=gnu23
LFLAGS=
AS=avr-as
AFLAGS=-mmcu=atmega328p

OBJS=vectors.o
OBJS+=init.o
OBJS+=main.o
OBJS+=lib/dev.o
OBJS+=lib/drivers/usart.o
OBJS+=lib/devices/console.o
OBJS+=lib/drivers/timer0.o
OBJS+=lib/os/process.o
OBJS+=lib/os/isr_proc_switch.o

debug:
	@echo "Building in debug mode..."
	$(MAKE) CFLAGS="$(CFLAGS) -DDEBUG" $(PROJECT).elf

$(PROJECT).elf: $(OBJS)
	$(CC) $(CFLAGS) $^ -lgcc -o $@

%.o: %.c
	$(CC) -c $(IFLAGS) $(LFLAGS) $(CFLAGS) $< -o $@

%.o: %.s
	$(CC) -c $(LFLAGS) $(CFLAGS) $(IFLAGS) $< -o $@

.PHONY:
clean:
	rm -f $(OBJS)
	rm -f $(PROJECT).elf

.PHONY:
run: $(PROJECT).elf
	simavr -f 16000000 -m atmega328p $<

