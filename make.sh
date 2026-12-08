#!/bin/bash

/bin/nasm -f elf64 -o ArraySyscall.o ArraySyscall.asm && \
/bin/nasm -f elf64 -o helper_asm.o helper_asm.asm && \
/bin/gcc main.c helper.h helper.c ArraySyscall.o helper_asm.o -o main
