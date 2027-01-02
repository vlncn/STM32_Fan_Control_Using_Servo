#ifndef _REGISTER_H_
#include <stdint.h>

#define _REGISTER_H_

// Base Addresses For Peripherals //

#define RCC_BASE   0x40021000U
#define TIM2_BASE  0x40000000U
#define GPIOA_BASE 0x40010800U
#define NVIC_BASE  0xE000E100U

#define GPIOA_EN    (1<<2)
#define TIM2_EN     (1<<0)

#define OUT_GP_PUSH_PULL_50 3

#define PIN_A1      1
#define PIN_MASK    0x0f




typedef struct gpio_t {
    uint32_t volatile  cr[2]; // 0x0 to 0x4 - port configuration register (low/high)
    uint32_t volatile  idr; // 0x8 - input data register
    uint32_t volatile  odr; // 0xC - output data register
    uint32_t volatile  bsrr; // 0x10 - bit set/reset register
    uint32_t volatile  brr; // 0x14 - bit reset register
    uint32_t volatile  lckr; // 0x18 - port configuration lock register
} gpio_t;

// Reset and clock control (page 99) //
typedef struct rcc_t {
    uint32_t volatile  cr; // 0x0 - control register
    uint32_t volatile  cfgr; // 0x4 - configuration register
    uint32_t volatile  cir; // 0x8 - interrupt register
    uint32_t volatile  apbr2; // 0xC - APB2 peripheral reset register
    uint32_t volatile  apbr1; // 0x10 - APB1 peripheral reset register
    uint32_t volatile  ahbe; // 0x14 - AHB peripheral clock enable register
    uint32_t volatile  apbe2; // 0x18 - APB2 peripheral enable register
    uint32_t volatile  apbe1; // 0x1C - APB1 peripheral enable register
    uint32_t volatile  bdcr; // 0x20 - backup domain control register
    uint32_t volatile  csr; // 0x24 - control/status register
} rcc_t;

typedef struct timer_t {
    uint32_t volatile cr[2]; // 0x0 to 0x4 - control register (low/high)
    uint32_t volatile smcr; // 0x8 - slave mode control register
    uint32_t volatile dier; // 0xC - DMA/Interrupt enable register
    uint32_t volatile sr; // 0x10 - status register
    uint32_t volatile egr; // 0x14 - event generation register
    uint32_t volatile ccmr[2]; // 0x18 to 0x1C - capture/compare mode register (low/high)
    uint32_t volatile ccer; // 0x20 - capture/compare enable register
    uint32_t volatile cnt; // 0x24 - counter
    uint32_t volatile psc; // 0x28 - prescaler
    uint32_t volatile arr; // 0x2C - auto-reload register
    unsigned long __padding0; // 0x30 padding
    uint32_t volatile ccr[4]; // 0x34 to 0x40 - capture/compare register
    unsigned long __padding1; // 0x44 padding
    uint32_t volatile dcr; // 0x48 -  DMA control register
    uint32_t volatile dmar; // 0x4C - DMA address for full transfer
} timer_t;



void rcc_init(void);

void timer_init(void);

void nvic_enable(unsigned char irq_pos);

void pinA_mode(unsigned char pin, unsigned char mode);

#endif /* _REGISTER_H_ */