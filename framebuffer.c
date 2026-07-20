#include "mmio.h"

#define MBOX_READ       0x0000B880
#define MBOX_STATUS     0x0000B898
#define MBOX_WRITE      0x0000B8A0
#define MBOX_FULL       0x80000000
#define MBOX_EMPTY      0x40000000

volatile uint32_t __attribute__((aligned(16))) mbox[36];

uint32_t width, height, pitch;
unsigned char *fb;

int init_framebuffer() {
    mbox[0] = 35 * 4;   // INCREASED BUFFER SIZE to fit the new tag
    mbox[1] = 0;        // This is a Request

    mbox[2] = 0x48003;  // Tag: Set physical display
    mbox[3] = 8;        // Value buffer size
    mbox[4] = 0;        // CHANGED TO 0: QEMU requires this to be 0 for requests!
    mbox[5] = 1920;     // Width
    mbox[6] = 1080;     // Height

    mbox[7] = 0x48004;  // Tag: Set virtual display
    mbox[8] = 8;
    mbox[9] = 0;        // CHANGED TO 0
    mbox[10] = 1920; 
    mbox[11] = 1080;

    mbox[12] = 0x48005; // Tag: Set color depth
    mbox[13] = 4;
    mbox[14] = 0;       // CHANGED TO 0
    mbox[15] = 32;      // 32-bit color

    mbox[16] = 0x40001; // Tag: Allocate buffer
    mbox[17] = 8;
    mbox[18] = 0;       // CHANGED TO 0
    mbox[19] = 16;      // Alignment
    mbox[20] = 0;

    // ADDED NEW TAG: Get Pitch
    mbox[21] = 0x40008; // Tag: Get Pitch
    mbox[22] = 4;
    mbox[23] = 0;       // Request indicator must be 0
    mbox[24] = 0;       // The GPU will write the pitch value here!

    mbox[25] = 0;       // End Tag

    // Calculate the memory address to send to the GPU
    uint32_t r = (uint32_t)(((uintptr_t)((volatile void *)mbox)) & ~0xF) | 8;

    // Wait for the mailbox to be ready, then send
    while (mmio_read(MBOX_STATUS) & MBOX_FULL);
    mmio_write(MBOX_WRITE, r);

    // Wait for the response
    while (1) {
        while (mmio_read(MBOX_STATUS) & MBOX_EMPTY);
        if (mmio_read(MBOX_READ) == r) {
            // Check if the GPU processed the request successfully
            if (mbox[1] == 0x80000000) {
                // Ensure the GPU actually allocated memory
                if (mbox[19] != 0) {
                    fb = (unsigned char *)((uintptr_t)(mbox[19] & 0x3FFFFFFF));
                    width = mbox[5];
                    height = mbox[6];
                    pitch = mbox[24]; // GRAB THE PITCH FROM THE GPU
                    return 1;
                }
            }
            return 0; // GPU refused allocation
        }
    }
}