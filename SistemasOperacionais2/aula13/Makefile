PRE = riscv64-linux-gnu-
CC = $(PRE)gcc
LD = $(PRE)ld
QEMU = qemu-system-riscv64

CFLAGS = -ffreestanding #COMPILAÇAO SEM SUPORTE DO SISTEMA OPERACINAL
CFLAGS += -march=rv64g -mabi=lp64 #arquitetura RISCV-64 bits
CFLAGS += -Wall #queremos todos os warnning!
CFLAGS += -c -g -O0 #compilaçào sem otimização e com debug(g)

LDFLAGS = -nostdlib #não usar bibliotecas padrão
#LDFLAGS += -Ttext=0x80000000 #endereço de inicio do programa
LDFLAGS += -Tkernel.ld #script do linker

OBJ = boot.o main.o uart.o perimetro.o printf.o memory.o trap_handler.o trap.o syscall.o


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

debug:
	$(QEMU) -append 'console=ttyS0'  -nographic -serial mon:stdio -smp 4 -machine virt -bios none -kernel kernel -S -gdb tcp::1234

