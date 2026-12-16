static void debug_putc(char c) {
  __asm__ volatile("outb %0, $0xe9" : : "a"(c));
}

static void debug_puts(const char *str) {
  while (*str)
    debug_putc(*str++);
}

void kernel_main(void) {
  debug_puts("Monarch OS\n");
  debug_puts("Version 0.0.1\n");
  debug_puts("\n");
  debug_puts("[ OK ] Kernel started\n");
  debug_puts("[ OK ] Entered C environment\n");
}
