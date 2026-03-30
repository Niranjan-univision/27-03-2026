#==============================
# MakeFile for kernel Module
# ============================

#Step 1: Name of the module
obj-m += Single_Input_Module_Paramter.o

#Step 2: get the kernel version
KERNEL_VERSION:= $(shell uname -r)

#Step 3: Get the kernel directory
KDIR:= /lib/modules/$(KERNEL_VERSION)/build

#Step 4: Get the PWD for make file
PWD:= $(shell pwd)

#Step 5:Build Module
all:
	#Invoke kernel build system
	# -C $(KDIR) --> Change to Kernel Directory
	# M = $(PWD) --> Tell Kernel where module source is
	# modules --> build kernel modules
	$(MAKE) -C $(KDIR) M=$(PWD) modules

clean:
	#Remove all generated files(.o, .ko, .mo)
	$(MAKE) -C $(KDIR) M=$(PWD) clean
