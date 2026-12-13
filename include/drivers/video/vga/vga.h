#pragma once

#include <stdint.h>

#define VGA_MEMORY 0xB8000

static volatile uint16_t *const vga = (volatile uint16_t *)VGA_MEMORY;

void vga_putchar(const char c);
void vga_set_char_color(uint8_t text_color, uint8_t background_color);
