#include <arch/x86_64/interrupts/pic.h>
#include <drivers/input/keyboard.h>

#include <stdbool.h>
#include <stdint.h>

#include <libk/kprintf.h>

void ps_two_keyboard_driver(void)
{
    uint8_t status = inb(0x64);
    if (!(status & 0x01)) {
        goto out_eoi;
    }

    uint8_t scancode     = inb(0x60);
    bool    key_released = (scancode & 0x80) != 0;
    uint8_t key_code     = scancode & 0x7F;

    if (key_released) {
        kprintf(COLOR_YELLOW, COLOR_RED, "Key released: \n");
        kprintf_hex64(COLOR_YELLOW, COLOR_RED, key_code);
    } else {
        kprintf(COLOR_YELLOW, COLOR_RED, "Key pressed: \n");
        kprintf_hex64(COLOR_YELLOW, COLOR_RED, key_code);
    }

out_eoi:
    pic_send_eoi(1);
}
