#include <arch/x86_64/interrupts/interrupt_frame.h>
#include <drivers/input/keyboard.h>
#include <kernel/irq/irq.h>

void keyboard_interrupt_handler(interrupt_frame_t* frame) { ps_two_keyboard_driver(); }
