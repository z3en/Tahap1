obj-m += medicos_stats.o
KDIR ?= $(wildcard ~/buildroot-2026.02/output/build/linux-[0-9]*)
PWD := $(shell pwd)
all:
	$(MAKE) -C $(KDIR) M=$(PWD) ARCH=x86_64 CROSS_COMPILE=~/buildroot-2026.02/output/host/bin/x86_64-linux- modules
clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean
