#include "register.h"

void rcc_init(void) {
    rcc_t *rcc = (rcc_t *)(RCC_BASE);
    rcc->apbe1 |= TIM2_EN; // enable tim2
    rcc->apbe2 |= GPIOA_EN; // enable all GPIO pins
}

void timer_init(void);

void nvic_enable(unsigned char irq_pos) {
	uint32_t volatile *nvic = (uint32_t *)(NVIC_BASE);
	unsigned char idx = irq_pos / 32;
	unsigned char shift_by = irq_pos % 32;
	*nvic = (1 << shift_by);
}

void pinA_mode(unsigned char pin, unsigned char mode) {
    gpio_t *gpio = (gpio_t *) GPIOA_BASE;
    unsigned char bit = pin & PIN_MASK; // mask the input to get the pin number
    unsigned char shift_by = (bit % 8) * 4;
    unsigned char reg_idx = bit / 8; // get lo/hi control register index
    unsigned long config = gpio->cr[reg_idx] & ~(0xf << shift_by);
    gpio->cr[reg_idx] = (config | (mode << shift_by));
}