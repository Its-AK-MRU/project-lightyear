.section ".text.boot"
.global _start

_start:
    // Safely check processor affinity core ID
    mrs     x1, mpidr_el1
    and     x1, x1, #3
    cbz     x1, core_zero_jump
    
halt_loop:
    wfe
    b       halt_loop

core_zero_jump:
    // Set execution stack pointer below safely allocated entry space
    ldr     x1, =_start
    mov     sp, x1

    // Instantly zero out BSS segment allocation space
    ldr     x1, =__bss_start
    ldr     x2, =__bss_end
bss_clear_loop:
    cmp     x1, x2
    b.eq    jump_to_main
    str     xzr, [x1], #8
    b       bss_clear_loop

jump_to_main:
    bl      main
    b       halt_loop