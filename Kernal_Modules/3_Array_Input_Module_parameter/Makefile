#============================
# Kernel Module MakeFile
# ===========================

#Step 1: Create Objective File
obj-m += Array_Input_Module_Paramater.o

#Step 2: Get Kernel version
KERNEL_VERSION:= $(shell uname -r)

#Step 3: Get the kernel Working Directory
KDIR:= /lib/modules/$(KERNEL_VERSION)/build

#Step 4: Get Present Working Directory
PWD:= $(shell pwd)

#Step 5: Builld the target
all: 
	$(MAKE) -C $(KDIR) M=$(PWD) modules

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean
