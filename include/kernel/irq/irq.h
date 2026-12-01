#pragma once

#include <arch/x86_64/interrupts/interrupt_frame.h>

void keyboard_interrupt_handler(interrupt_frame_t* frame);
