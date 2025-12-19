CROSS_COMPILE:=~/x-tools/i386-unknown-elf/bin/i386-unknown-elf-
SRC:=src/
AS:=$(CROSS_COMPILE)as
CC:=$(CROSS_COMPILE)gcc
CXX:=$(CROSS_COMPILE)g++
CXXFLAGS:=-g -O2 -Wall -Wextra
LDFLAGS:=-T $(SRC)linker.ld -ffreestanding -O2 -nostartfiles

all: myos.bin

# Шаблонное правило для компиляции .cpp файлов из директории SRC
%.o: $(SRC)%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Шаблонное правило для .s (ассемблер) файлов из директории SRC
%.o: $(SRC)%.s
	$(AS) $< -o $@

myos.bin: boot.o kernel.o gdt.o interrupts.o terminal.o allocator.o stdlib.o IO.o vfs.o #processes.o
	$(CXX) $(LDFLAGS) -o $@ $^

.PHONY: clean

clean:
	rm -rf *.o
	rm -rf myos.bin