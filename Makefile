OBJECTS := obj/boot.o obj/init.o
ELF = obj/kernel.elf
BIN = obj/kernel.bin

GCCPREFIX := arm-none-eabi-

CC	:= $(GCCPREFIX)gcc 
CFLAGS := -mcpu=arm1176jzf-s -fpic -ffreestanding

OBJCOPY	:= $(GCCPREFIX)objcopy

QEMU := qemu-system-arm 
QEMUOPTS = -m 256 -M raspi2 -serial stdio -kernel $(ELF)

all: $(ELF) $(BIN)

obj/boot.o: boot/boot.S
	mkdir -p obj/
	$(CC) $(CFLAGS) -c boot/boot.S -o obj/boot.o

obj/init.o: kern/init.c
	mkdir -p obj/
	$(CC) $(CFLAGS) -c kern/init.c -o obj/init.o

$(ELF): $(OBJECTS)
	mkdir -p obj/
	$(CC) -T kernel.ld -o $(ELF) -ffreestanding -O2 -nostdlib $(OBJECTS)

$(BIN): $(ELF)
	mkdir -p obj/
	$(OBJCOPY) $(ELF) -O binary $(BIN) 

qemu: $(ELF) 
	$(QEMU) $(QEMUOPTS)

clean:
	rm -rf obj/ qemu.log

.PHONY: clean all qemu qemu-nox