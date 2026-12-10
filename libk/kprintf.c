#include <drivers/video/vga/vga.h>
#include <libk/kprintf.h>

#include <stddef.h>
#include <stdint.h>

static volatile uint16_t* const vga = (volatile uint16_t*)VGA_MEMORY;

void kprintf(uint8_t text_color, uint8_t background_color, const char* str)
{
    vga_set_char_color(text_color, background_color);

    for (size_t i = 0; str[i] != '\0'; i++) {
        vga_putchar(str[i]);
    }
}

void kputchar(uint8_t text_color, uint8_t background_color, const char c)
{
    vga_set_char_color(text_color, background_color);

    vga_putchar(c);
}

void kprintf_hex64(uint8_t text_color, uint8_t background_color, uint64_t value)
{
    vga_set_char_color(text_color, background_color);

    char hex_characters[] = "0123456789ABCDEF";

    vga_putchar('0');
    vga_putchar('x');

    for (int i = 15; i >= 0; i--) {
        int nibble = (value >> (i * 4)) & 0x0F;
        vga_putchar(hex_characters[nibble]);
    }
}

void clear_screen()
{
    for (int i = 0; i < 80 * 25; i++) {
        vga[i] = 0x0720;
    }
}
