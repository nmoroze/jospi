OBJDIR := obj

# Run 'make V=1' to turn on verbose commands, or 'make V=0' to turn them off.
ifeq ($(V),1)
override V =
endif
ifeq ($(V),0)
override V = @
endif

GCCPREFIX := arm-none-eabi-

CC		:= $(GCCPREFIX)gcc -pipe
AS		:= $(GCCPREFIX)as
AR		:= $(GCCPREFIX)ar
LD		:= $(GCCPREFIX)ld
OBJCOPY	:= $(GCCPREFIX)objcopy
OBJDUMP	:= $(GCCPREFIX)objdump
NM		:= $(GCCPREFIX)nm

CFLAGS := -mcpu=arm1176jzf-s -fpic -ffreestanding -I .

# Linker flags for JOS user programs
ULDFLAGS := -T user/user.ld

GCC_LIB := -lgcc 

# Lists that the */Makefrag makefile fragments will add to
OBJDIRS :=

KERN_CFLAGS := $(CFLAGS) -DJOS_KERNEL #-gstabs
USER_CFLAGS := $(CFLAGS) -DJOS_USER #-gstabs

all: $(KERNELF) $(KERNBIN)

include kern/Makefrag
include lib/Makefrag
include user/Makefrag

QEMU := qemu-system-arm 
QEMUOPTS = -m 256 -M raspi2 -serial stdio -kernel $(KERNELF)

qemu: $(KERNELF) 
	$(QEMU) $(QEMUOPTS)

qemu-gdb: $(KERNELF)
	$(QEMU) $(QEMUOPTS) -s -S

clean:
	rm -rf $(OBJDIR) qemu.log user/user_programs.c user/uprog_loader

.PHONY: clean all qemu qemu-nox
