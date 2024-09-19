PRE = riscv64-linux-gnu-
CC = $(PRE)gcc
LD = $(PRE)ld
QEMU = qemu-system-riscv64

CFLAGS = -ffreestanding #COMPILAÇAO SEM SUPORTE DO SISTEMA OPERACINAL
CFLAGS += -march=rv64g -mabi=lp64 #
CFLAGS += -Wall #queremos todos os warnning
CFLAGS += -c -g -O0

LDFLAGS = -nostdlib
LDFLAGS += -Ttext=0x80000000

OBJ = boot.o main.o uart.o perimetro.o printf.o


kernel: $(OBJ)
	$(LD) $(LDFLAGS) -o kernel $(OBJ)

%.o: %.s
	$(CC) $(CFLAGS) $<

%.o: %.c
	$(CC) $(CFLAGS) $<

clean:
	@rm -f *.o kernel

run: 
	$(QEMU) -append 'console=ttyS0'  -nographic -serial mon:stdio -smp 4 -machine virt -bios none -kernel kernel

