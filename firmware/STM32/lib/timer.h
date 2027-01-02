#ifndef _TIMER_H_
#define _TIMER_H_

#include "register.h"

#define HSI_MHZ 8000000U  // 8 MHz clock
#define PCLK1   36000000U // 36 MHz clock
#define PCLK2   72000000U // 72 MHz clock

#define TIM2    2

#define TIM_IRQ_START_POS 28

//  Output compare modes (pg 414) //
typedef enum output_compare_mode_t {
    // OC1REF toggles when TIMx_CNT=TIMx_CCR1
    TOGGLE = (3 << 4),
    // enables timer PWM mode and corresponding preload register
    PWM = ((6 << 4)|(1<<3)),

} output_compare_mode_t;

#define TOGGLE  (3 << 4)
#define PWM     ((6 << 4)|(1<<3)) // enables timer PWM mode and corresponding preload register


unsigned long get_timer_cnt(unsigned char timer);
void tim2_handle(void);
void enable_chan(unsigned char timer, unsigned char mode, unsigned char channel, unsigned long load);
void timer_init(unsigned char timer, unsigned long prescaler, unsigned long period);

#endif
