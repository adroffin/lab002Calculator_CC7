#!/bin/bash
set -e

echo "Cleaning up previous build files..."
rm -f *.o calculadora.elf calculadora.bin

echo "Assembling root.s..."
arm-none-eabi-as -o root.o root.s

echo "Compiling OS layer..."
arm-none-eabi-gcc -c -ffreestanding -nostdlib -IOS -ILibrary -IUser OS/os.c -o os.o


echo "Compiling Library layer..."
arm-none-eabi-gcc -c -ffreestanding -nostdlib -IOS -ILibrary -IUser Library/string.c -o string.o
arm-none-eabi-gcc -c -ffreestanding -nostdlib -IOS -ILibrary -IUser Library/stdio.c -o stdio.o

echo "Compiling User layer..."
arm-none-eabi-gcc -c -ffreestanding -nostdlib -IOS -ILibrary -IUser User/main.c -o main.o

echo "Linking..."
arm-none-eabi-gcc -T linker.ld \
    -nostdlib -ffreestanding \
    root.o os.o string.o stdio.o main.o \
    -lgcc \
    -o calculadora.elf

echo "Converting ELF to binary..."
arm-none-eabi-objcopy -O binary calculadora.elf calculadora.bin

echo "Running QEMU..."
qemu-system-arm -M versatilepb -nographic -kernel calculadora.elf
