#ifndef MONARCH_KERNEL_VGA_H
#define MONARCH_KERNEL_VGA_H

/* VGA colors */

enum vga_color {
  VGA_BLACK = 0x0,
  VGA_BLUE = 0x1,
  VGA_GREEN = 0x2,
  VGA_CYAN = 0x3,
  VGA_RED = 0x4,
  VGA_MAGENTA = 0x5,
  VGA_BROWN = 0x6,
  VGA_LIGHT_GRAY = 0x7,
  VGA_DARK_GRAY = 0x8,
  VGA_LIGHT_BLUE = 0x9,
  VGA_LIGHT_GREEN = 0xA,
  VGA_LIGHT_CYAN = 0xB,
  VGA_LIGHT_RED = 0xC,
  VGA_LIGHT_MAGENTA = 0xD,
  VGA_YELLOW = 0xE,
  VGA_WHITE = 0xF
};

/* Combine foreground and background colors */

#define VGA_COLOR(fg, bg) (((bg) << 4) | (fg))

/* Public driver functions */

void vga_clear(void);

void vga_write(const char *text, unsigned char color);

#endif
