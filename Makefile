OBJDIR := obj

# Kernel output files
ELF = obj/kernel.elf
BIN = obj/kernel.bin

GCCPREFIX := arm-none-eabi-

CC	:= $(GCCPREFIX)gcc 
CFLAGS := -mcpu=arm1176jzf-s -fpic -ffreestanding -I .

OBJCOPY	:= $(GCCPREFIX)objcopy

QEMU := qemu-system-arm 
QEMUOPTS = -m 256 -M raspi2 -serial stdio -kernel $(ELF)

all: $(ELF) $(BIN)

include lib/Makefrag
include user/Makefrag
include kern/Makefrag

qemu: $(ELF) 
	$(QEMU) $(QEMUOPTS)

qemu-gdb: $(ELF)
	$(QEMU) $(QEMUOPTS) -s -S

clean:
	rm -rf $(OBJDIR) qemu.log

.PHONY: clean all qemu qemu-nox
