#ifndef MMIO_H
#define MMIO_H

#include <stdint.h>

// Add ULL to explicitly make this a 64-bit integer
#define MMIO_BASE       0xFE000000ULL

// Cast the address explicitly to a pointer
static inline void mmio_write(uint32_t reg, uint32_t data) {
    *(volatile uint32_t*)(uintptr_t)(MMIO_BASE + reg) = data;
}

static inline uint32_t mmio_read(uint32_t reg) {
    return *(volatile uint32_t*)(uintptr_t)(MMIO_BASE + reg);
}

#endif