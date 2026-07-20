set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR aarch64)

set(CMAKE_C_COMPILER "E:/ARM GNU MINGW i686-AARCH64-NONE-ELF/bin/aarch64-none-elf-gcc.exe")
set(CMAKE_CXX_COMPILER "E:/ARM GNU MINGW i686-AARCH64-NONE-ELF/bin/aarch64-none-elf-g++.exe")
set(CMAKE_ASM_COMPILER "E:/ARM GNU MINGW i686-AARCH64-NONE-ELF/bin/aarch64-none-elf-gcc.exe")
set(CMAKE_OBJCOPY "E:/ARM GNU MINGW i686-AARCH64-NONE-ELF/bin/aarch64-none-elf-objcopy.exe")

# Prevent CMake from executing default compiler sanity link tests
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# Direct execution flags for the Pi 4 Cortex-A72 cores
set(CMAKE_C_FLAGS "-mcpu=cortex-a72 -ffreestanding -nostdlib -nostartfiles -O2" CACHE STRING "" FORCE)
set(CMAKE_ASM_FLAGS "-mcpu=cortex-a72" CACHE STRING "" FORCE)