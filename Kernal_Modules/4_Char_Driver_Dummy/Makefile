# Name of your driver file (without .c)
obj-m += Char_Driver.o

# Kernel build directory
KDIR := /lib/modules/$(shell uname -r)/build

# Current working directory
PWD := $(shell pwd)

# Build module
all:
	make -C $(KDIR) M=$(PWD) modules

# Clean build files
clean:
	make -C $(KDIR) M=$(PWD) clean
