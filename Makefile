ifneq ($(KERNELRELEASE),)

obj-m := hello1.o hello2.o
ccflags-y += -g
ccflags-y += -I$(src)/inc

else

KDIR ?= ~/repos/linux-stable

default:
	$(MAKE) -C $(KDIR) M=$$PWD modules
	cp hello1.ko hello1.ko.unstripped
	cp hello2.ko hello2.ko.unstripped

clean:
	$(MAKE) -C $(KDIR) M=$$PWD clean

endif
