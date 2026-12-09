#include <arch/x86_64/interrupts/pic.h>
#include <drivers/input/keyboard.h>

#include <stdbool.h>
#include <stdint.h>

#include <libk/kprintf.h>

typedef enum keycode { KEY_NONE = 0, KEY_A, KEY_COUNT } keycode_t;

static const keycode_t scancode_to_keycode[128] = {[0x1E] = KEY_A};

static const char keycode_to_ascii[KEY_COUNT] = {[KEY_NONE] = '\0', [KEY_A] = 'a'};

static keycode_t translate_scancode_set1(uint8_t scancode)
{
    uint8_t base_code = scancode & 0x7F;
    return scancode_to_keycode[base_code];
}

static char keycode_to_char(keycode_t key)
{
    if (key <= KEY_NONE || key >= KEY_COUNT) {
        return '\0';
    }

    return keycode_to_ascii[key];
}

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
        goto out_eoi;
    } else {
        kprintf(COLOR_YELLOW, COLOR_RED, "Key pressed: \n");
        kprintf_hex64(COLOR_YELLOW, COLOR_RED, key_code);
    }

out_eoi:
    pic_send_eoi(1);
}
