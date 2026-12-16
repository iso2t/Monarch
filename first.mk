.RECIPEPREFIX := >

.PHONY: run

CFLAGS := -m32 \
          -ffreestanding \
          -fno-pie \
          -fno-stack-protector \
          -Wall \
          -Wextra \
          -g \
          -Ikernel/include

OUT := build/first

DISPLAY_BACKEND ?= gtk

$(OUT)/monarch.elf: kernel/arch/x86/boot.asm \
                     kernel/core/main.c \
                     kernel/drivers/vga.c \
                     kernel/include/kernel/vga.h \
                     kernel/first.ld \
                     first.mk
>mkdir -p $(OUT)
>nasm -f elf32 kernel/arch/x86/boot.asm -o $(OUT)/boot.o
>gcc $(CFLAGS) -c kernel/core/main.c -o $(OUT)/main.o
>gcc $(CFLAGS) -c kernel/drivers/vga.c -o $(OUT)/vga.o
>ld -m elf_i386 -z noexecstack -T kernel/first.ld -o $@ $(OUT)/boot.o $(OUT)/main.o $(OUT)/vga.o

run: $(OUT)/monarch.elf
>qemu-system-x86_64 -kernel $< -nic none -vga std -display $(DISPLAY_BACKEND) -debugcon stdio -no-reboot
