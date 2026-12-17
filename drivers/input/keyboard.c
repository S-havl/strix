#include <arch/x86_64/interrupts/pic.h>
#include <drivers/input/keyboard.h>

#include <stdbool.h>
#include <stdint.h>

#include <libk/kprintf.h>

typedef enum keycode {
    KEY_NONE = 0,
    KEY_A,
    KEY_B,
    KEY_C,
    KEY_D,
    KEY_E,
    KEY_F,
    KEY_G,
    KEY_H,
    KEY_I,
    KEY_J,
    KEY_K,
    KEY_L,
    KEY_M,
    KEY_N,
    KEY_O,
    KEY_P,
    KEY_Q,
    KEY_R,
    KEY_S,
    KEY_T,
    KEY_U,
    KEY_V,
    KEY_W,
    KEY_X,
    KEY_Y,
    KEY_Z,
    KEY_0,
    KEY_1,
    KEY_2,
    KEY_3,
    KEY_4,
    KEY_5,
    KEY_6,
    KEY_7,
    KEY_8,
    KEY_9,
    KEY_BACKTICK,
    KEY_HYPHEN,
    KEY_EQUALS,
    KEY_BACKSLASH,
    KEY_SPACE,
    KEY_COUNT
} keycode_t;

static const keycode_t scancode_to_keycode[128] = {
    [0x1E] = KEY_A,        [0x30] = KEY_B,      [0x2E] = KEY_C,      [0x20] = KEY_D,
    [0x12] = KEY_E,        [0x21] = KEY_F,      [0x22] = KEY_G,      [0x23] = KEY_H,
    [0x17] = KEY_I,        [0x24] = KEY_J,      [0x25] = KEY_K,      [0x26] = KEY_L,
    [0x32] = KEY_M,        [0x31] = KEY_N,      [0x18] = KEY_O,      [0x19] = KEY_P,
    [0x10] = KEY_Q,        [0x13] = KEY_R,      [0x1F] = KEY_S,      [0x14] = KEY_T,
    [0x16] = KEY_U,        [0x2F] = KEY_V,      [0x11] = KEY_W,      [0x2D] = KEY_X,
    [0x15] = KEY_Y,        [0x2C] = KEY_Z,      [0x0B] = KEY_0,      [0x02] = KEY_1,
    [0x03] = KEY_2,        [0x04] = KEY_3,      [0x05] = KEY_4,      [0x06] = KEY_5,
    [0x07] = KEY_6,        [0x08] = KEY_7,      [0x09] = KEY_8,      [0x0A] = KEY_9,
    [0x29] = KEY_BACKTICK, [0x0C] = KEY_HYPHEN, [0x0D] = KEY_EQUALS, [0x2B] = KEY_BACKSLASH,
    [0x39] = KEY_SPACE};

static const char keycode_to_ascii[KEY_COUNT] = {
    [KEY_NONE] = '\0',      [KEY_A] = 'a',        [KEY_B] = 'b',      [KEY_C] = 'c',
    [KEY_D] = 'd',          [KEY_E] = 'e',        [KEY_F] = 'f',      [KEY_G] = 'g',
    [KEY_H] = 'h',          [KEY_I] = 'i',        [KEY_J] = 'j',      [KEY_K] = 'k',
    [KEY_L] = 'l',          [KEY_M] = 'm',        [KEY_N] = 'n',      [KEY_O] = 'o',
    [KEY_P] = 'p',          [KEY_Q] = 'q',        [KEY_R] = 'r',      [KEY_S] = 's',
    [KEY_T] = 't',          [KEY_U] = 'u',        [KEY_V] = 'v',      [KEY_W] = 'w',
    [KEY_X] = 'x',          [KEY_Y] = 'y',        [KEY_Z] = 'z',      [KEY_0] = '0',
    [KEY_1] = '1',          [KEY_2] = '2',        [KEY_3] = '3',      [KEY_4] = '4',
    [KEY_5] = '5',          [KEY_6] = '6',        [KEY_7] = '7',      [KEY_8] = '8',
    [KEY_9] = '9',          [KEY_BACKTICK] = '`', [KEY_HYPHEN] = '-', [KEY_EQUALS] = '=',
    [KEY_BACKSLASH] = '\\', [KEY_SPACE] = ' '};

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

    uint8_t scancode = inb(0x60);
    bool key_released = (scancode & 0x80) != 0;
    uint8_t key_code = scancode & 0x7F;

    if (key_released) {
        goto out_eoi;
    } else {
        keycode_t key = translate_scancode_set1(key_code);
        char ascii_key = keycode_to_char(key);
        kputchar(COLOR_LIGHT_GREY, COLOR_BLACK, ascii_key);
        // kprintf_hex64(COLOR_YELLOW, COLOR_RED, key_code);
    }

out_eoi:
    pic_send_eoi(1);
}
