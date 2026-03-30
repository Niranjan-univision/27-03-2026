#==================================
# kernel Module Make File
#=================================

#step 1:- Name of the module (hello.c -> hello.o -> hello.ko)
obj-m += hello.o

#step2 :- Get the currently running kernel version
KERNEL_VERSION :=$(shell uname -r)

#step3: - get the kernel build directory (contains kernel header and build system)
KDIR := /lib/modules/$(KERNEL_VERSION)/build

#step4:- get the pwd where makefile exsits
PWD:= $(shell pwd)

#=================================
# Default target(build module)
#==================================
all:
	# Invoke kernel build system
	# -C $(KDIR) → switch to kernel build directory
	# M=$(PWD)   → tell kernel where module source is
	# modules    → build external modules
	$(MAKE) -C $(KDIR) M=$(PWD) modules

# ================================
# Clean build files
# ================================
clean:
	# Remove all generated files (.o, .ko, .mod.c, etc.)
	$(MAKE) -C $(KDIR) M=$(PWD) clean
