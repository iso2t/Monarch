.RECIPEPREFIX := >

.PHONY: run

build/first/monarch.elf: kernel/arch/x86/boot.asm kernel/core/main.c kernel/first.ld first.mk
>mkdir -p build/first
>nasm -f elf32 kernel/arch/x86/boot.asm -o build/first/boot.o
>gcc -m32 -ffreestanding -fno-pie -fno-stack-protector -Wall -Wextra -g -c kernel/core/main.c -o build/first/main.o
>ld -m elf_i386 -z noexecstack -T kernel/first.ld -o $@ build/first/boot.o build/first/main.o

run: build/first/monarch.elf
>qemu-system-x86_64 -kernel $< -nic none -display none -debugcon stdio -no-reboot
