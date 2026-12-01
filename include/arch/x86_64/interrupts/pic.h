#pragma once

#include <stdint.h>

void    pic_init(void);
uint8_t inb(uint16_t port);
void    pic_send_eoi(uint8_t irq);
