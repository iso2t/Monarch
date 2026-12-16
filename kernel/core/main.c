#include <kernel/vga.h>

static void debug_puts(const char *s) {
  while (*s) {
    __asm__ volatile("outb %0, $0xe9" : : "a"(*s));

    s++;
  }
}

void kernel_main(void) {
  vga_clear();

  vga_write("----------------------------------------\n", VGA_DARK_GRAY);

  vga_write("  MONARCH", VGA_LIGHT_BLUE);

  vga_write("  Version 0.0.2\n", VGA_LIGHT_GRAY);

  vga_write("----------------------------------------\n\n", VGA_DARK_GRAY);

  vga_write("[ OK ] ", VGA_LIGHT_GREEN);
  vga_write("Kernel loaded\n", VGA_LIGHT_GRAY);

  vga_write("[ OK ] ", VGA_LIGHT_GREEN);
  vga_write("VGA initialized\n", VGA_LIGHT_GRAY);

  vga_write("[ OK ] ", VGA_LIGHT_GREEN);
  vga_write("Debug console available\n", VGA_LIGHT_GRAY);

  vga_write("\nC:\\> ", VGA_WHITE);
}
