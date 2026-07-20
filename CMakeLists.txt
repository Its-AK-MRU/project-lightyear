cmake_minimum_required(VERSION 3.16)
project(LightyearOS C ASM)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Define our executable and all source files
add_executable(kernel8.elf 
boot.S
main.c 
framebuffer.c 
graphics.c 
timer.c)

# Apply bare-metal linker script and flags
target_link_options(kernel8.elf PRIVATE -T ${CMAKE_SOURCE_DIR}/linker.ld)

# Post-build step to convert ELF to a raw flat binary image file for the Pi 4
add_custom_command(TARGET kernel8.elf POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary kernel8.elf kernel8.img
    COMMENT "Generating bare-metal binary: kernel8.img"
)