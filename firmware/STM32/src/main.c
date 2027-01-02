#include <stdint.h>
#include "register.h"

/* ---- Symbols from the linker script ---- */
extern uint32_t _estack, _sidata, _sdata, _edata, _sbss, _ebss;

void Reset_Handler(void);
int  main(void);

/* ---- Minimal vector table: SP + reset vector ---- */
__attribute__((section(".isr_vector"), used))
void *const vector_table[] = {
    &_estack,
    Reset_Handler,
};

void Reset_Handler(void)
{
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;
    while (dst < &_edata) *dst++ = *src++;           /* copy .data */

    for (dst = &_sbss; dst < &_ebss; ) *dst++ = 0;   /* zero .bss */

    main();
    while (1);
}

int main(void){

    rcc_init();
    pinA_mode(PIN_A1, OUT_GP_PUSH_PULL_50);// Set Pin A1 as an output

    
}


/*
Testing purpose
Making it so port A1 is data source to control PWM output of a servo motor







*/