BITS 32

; ============================================
; Multiboot header
; ============================================

MAGIC equ 0x1BADB002

section .multiboot alloc align=4
    dd MAGIC
    dd 0
    dd -MAGIC

; ============================================
; Kernel stack
; ============================================

section .bss

align 16
    resb 16384
stack_top:


; ============================================
; Kernel entry point
; ============================================

section .text

global _start
extern kernel_main

_start:
    cli
    cld

    mov esp, stack_top

    call kernel_main

.halt:
    hlt
    jmp .halt
