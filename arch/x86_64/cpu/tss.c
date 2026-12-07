#include <arch/x86_64/cpu/tss.h>

tss_t tss __attribute__((aligned(16))) = {0};
