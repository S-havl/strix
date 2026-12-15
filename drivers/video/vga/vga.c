#include <drivers/video/vga/vga.h>

#include <stddef.h>
#include <stdint.h>

#define CRTC_ADDRESS_REGISTER 0x3D4
#define CRTC_DATA_REGISTER 0x3D5
#define CURSOR_START_REGISTER 0x0A
#define CURSOR_END_REGISTER 0x0B
#define CURSOR_LOCATION_HIGH_REGISTER 0x0E
#define CURSOR_LOCATION_LOW_REGISTER 0x0F

#define VGA_WIDTH 80U
#define VGA_HEIGHT 25U

static size_t cursor = 0;

static const uint8_t VGA_DEFAULT_COLOR = 0x07;
uint8_t VGA_COLOR = 0x0A;

static inline __attribute__((always_inline)) uint8_t inb(uint16_t port)
{
    uint8_t ret;
    __asm__ __volatile__("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

static inline __attribute__((always_inline)) void outb(uint16_t port, uint8_t val)
{
    __asm__ __volatile__("outb %0, %1" : : "a"(val), "Nd"(port));
}

static uint16_t vga_entry(char c, uint8_t color) { return ((uint16_t)color << 8) | (uint8_t)c; }

static void vga_scroll(void)
{
    const size_t max_cells = (size_t)VGA_WIDTH * (size_t)VGA_HEIGHT;
    const size_t last_row_start = (size_t)(VGA_HEIGHT - 1U) * (size_t)VGA_WIDTH;

    for (size_t i = (size_t)VGA_WIDTH; i < max_cells; i++) {
        vga[i - (size_t)VGA_WIDTH] = vga[i];
    }

    for (size_t i = last_row_start; i < max_cells; i++) {
        vga[i] = vga_entry(' ', VGA_DEFAULT_COLOR);
    }

    cursor = last_row_start;
}

static void vga_sync_cursor(size_t pos)
{
    uint16_t p = (uint16_t)pos;

    outb(CRTC_ADDRESS_REGISTER, CURSOR_LOCATION_LOW_REGISTER);
    outb(CRTC_DATA_REGISTER, (uint8_t)(p & 0xFFU));

    outb(CRTC_ADDRESS_REGISTER, CURSOR_LOCATION_HIGH_REGISTER);
    outb(CRTC_DATA_REGISTER, (uint8_t)((p >> 8) & 0xFFU));
}

void vga_set_cursor_pos(uint16_t x, uint16_t y)
{
    vga_sync_cursor((size_t)y * VGA_WIDTH + (size_t)x);
}

void vga_putchar(const char c)
{
    const size_t max_cells = (size_t)VGA_WIDTH * (size_t)VGA_HEIGHT;

    if (cursor >= max_cells) {
        vga_scroll();
    }

    if (c == '\n') {
        cursor += (size_t)VGA_WIDTH - (cursor % (size_t)VGA_WIDTH);
        if (cursor >= max_cells) {
            vga_scroll();
        }

        vga_sync_cursor(cursor);
        return;
    }

    vga[cursor] = ((uint16_t)VGA_COLOR << 8) | (uint8_t)c;
    cursor++;

    if (cursor >= max_cells) {
        vga_scroll();
    }

    vga_sync_cursor(cursor);
}

void vga_set_char_color(uint8_t text_color, uint8_t background_color)
{
    VGA_COLOR = ((background_color & 0x0F) << 4) | (text_color & 0x0F);
}
