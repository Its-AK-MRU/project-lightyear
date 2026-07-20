#include "timer.h"

// The System Timer Counter Lower 32-bits register on RPi 4
#define TIMER_CLO 0xFE003004 

void delay_ms(uint32_t ms) {
    // Direct volatile pointer forces the CPU to re-read the hardware register every loop
    volatile uint32_t *timer_register = (volatile uint32_t *)TIMER_CLO;
    
    uint32_t start = *timer_register;
    uint32_t wait_ticks = ms * 1000;
    
    while ((*timer_register - start) < wait_ticks) {
        // Prevent the CPU from optimizing the empty loop away
        asm volatile("nop");
    }
}