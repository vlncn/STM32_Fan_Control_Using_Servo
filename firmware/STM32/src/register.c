#include "register.h"

void rcc_init(void) {
    rcc_t *rcc = (rcc_t *)(RCC_BASE);
    rcc->apbe1 |= 1<<0; // enable tim2
    rcc->apbe2 |= (1<<2|1<<3); // enable all GPIO pins
}

void timer_init(void);