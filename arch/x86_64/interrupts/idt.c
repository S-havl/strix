#include <arch/x86_64/interrupts/idt.h>
#include <stdint.h>

#define IDT_SIZE 256
#define KERNEL_CS 0x08

#pragma pack(push, 1)
typedef struct idt_entry {
    uint16_t offset_low;
    uint16_t selector;
    uint8_t  ist;
    uint8_t  type_attributes;
    uint16_t offset_mid;
    uint32_t offset_high;
    uint32_t zero;
} idt_entry_t;

typedef struct idtr {
    uint16_t limit;
    uint64_t base;
} idtr_t;
#pragma pack(pop)

idt_entry_t idt[IDT_SIZE];
idtr_t      idtr;

static void set_idt_entry(idt_entry_t* entry, uint64_t offset, uint16_t selector, uint8_t ist,
                          uint8_t type_attributes)
{
    *entry = (idt_entry_t){0};

    entry->offset_low      = offset & 0xFFFF;
    entry->selector        = selector;
    entry->ist             = ist & 0x7;
    entry->type_attributes = type_attributes;
    entry->offset_mid      = (offset >> 16) & 0xFFFF;
    entry->offset_high     = (offset >> 32) & 0xFFFFFFFF;
    entry->zero            = 0;
}

extern void* isr_stub_table[];

void idt_init(void)
{
    idtr.limit = sizeof(idt) - 1;
    idtr.base  = (uint64_t)&idt;

    for (int i = 0; i < 34; i++) {
        set_idt_entry(&idt[i], (uint64_t)(uintptr_t)isr_stub_table[i], KERNEL_CS, 0, 0x8E);
    }

    __asm__ volatile("lidt %0" : : "m"(idtr) : "memory");
}
