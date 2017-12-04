SOURCES := $(wildcard kern/*.c)
SOURCES += $(wildcard lib/*.c)

OBJECTS := $(patsubst %.c, obj/%.o, $(SOURCES))
OBJECTS += obj/entry.o
OBJECTS += obj/trapentry.o

ELF = obj/kernel.elf
BIN = obj/kernel.bin

GCCPREFIX := arm-none-eabi-

CC	:= $(GCCPREFIX)gcc 
CFLAGS := -mcpu=arm1176jzf-s -fpic -ffreestanding -I .

OBJCOPY	:= $(GCCPREFIX)objcopy

QEMU := qemu-system-arm 
QEMUOPTS = -m 256 -M raspi2 -serial stdio -kernel $(ELF)

all: $(ELF) $(BIN)

obj/entry.o: kern/entry.S
	@mkdir -p obj/
	$(CC) $(CFLAGS) -c kern/entry.S -o obj/entry.o

obj/trapentry.o: kern/trapentry.S
	@mkdir -p obj/
	$(CC) $(CFLAGS) -c kern/trapentry.S -o obj/trapentry.o

obj/kern/%.o: kern/%.c
	@mkdir -p obj/kern/
	$(CC) $(CFLAGS) -c $< -o $@

obj/lib/%.o: lib/%.c
	@mkdir -p obj/lib/
	$(CC) $(CFLAGS) -c $< -o $@

$(ELF): $(OBJECTS)
	@mkdir -p obj/
	$(CC) -T kern/kernel.ld -o $(ELF) -ffreestanding -O2 -nostdlib $(OBJECTS) -lgcc

$(BIN): $(ELF)
	@mkdir -p obj/
	$(OBJCOPY) $(ELF) -O binary $(BIN) 

qemu: $(ELF) 
	$(QEMU) $(QEMUOPTS)

qemu-gdb: $(ELF)
	$(QEMU) $(QEMUOPTS) -s -S

clean:
	rm -rf obj/ qemu.log

.PHONY: clean all qemu qemu-nox
