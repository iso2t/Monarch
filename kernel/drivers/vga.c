#include <kernel/vga.h>

enum { WIDTH = 80, HEIGHT = 25, CELLS = WIDTH * HEIGHT };

static volatile unsigned short *const screen =
    (volatile unsigned short *)0xB8000;

static unsigned pos;

void vga_clear(void) {
  for (unsigned i = 0; i < CELLS; i++) {
    screen[i] = 0x0720;
  }

  pos = 0;
}

static void scroll(void) {
  /* Move every row up by one */

  for (unsigned i = WIDTH; i < CELLS; i++) {
    screen[i - WIDTH] = screen[i];
  }

  /* Clear the final row */

  for (unsigned i = CELLS - WIDTH; i < CELLS; i++) {
    screen[i] = 0x0720;
  }

  /* Move our writing position up one row */

  pos -= WIDTH;
}

void vga_write(const char *text, unsigned char color) {
  while (*text) {
    unsigned char c = *text++;

    if (c == '\n') {
      pos += WIDTH - pos % WIDTH;
    } else {
      screen[pos++] = (color << 8) | c;
    }

    if (pos >= CELLS) {
      scroll();
    }
  }
}
