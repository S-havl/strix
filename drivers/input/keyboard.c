#include <arch/x86_64/interrupts/pic.h>
#include <drivers/input/keyboard.h>

#include <libk/kprintf.h>

void ps_two_keyboard_driver(void)
{
    uint8_t scancode = inb(0x60); // read port 0x60
    (void)scancode;               // testing scancode

    kprintf(COLOR_YELLOW, COLOR_RED, "Key pressed.\n");
    pic_send_eoi(1);
}
