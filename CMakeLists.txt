cmake_minimum_required(VERSION 3.25)

# ── Export compile_commands.json for IDE IntelliSense ──
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ── HPM6280 Dual-Core HelloWorld ──
# Flash XIP: both cores run from SPI Flash
# Usage: cmake -B build && cmake --build build -j

# ── Toolchain ──
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_VERSION 1)
set(TOOLCHAIN "$ENV{GNURISCV_TOOLCHAIN_PATH}")
if("${TOOLCHAIN}" STREQUAL "")
    set(TOOLCHAIN "/opt/riscv")
endif()
set(CMAKE_C_COMPILER "${TOOLCHAIN}/bin/riscv32-unknown-elf-gcc")
set(CMAKE_ASM_COMPILER "${TOOLCHAIN}/bin/riscv32-unknown-elf-gcc")
set(CMAKE_AR "${TOOLCHAIN}/bin/riscv32-unknown-elf-ar")
set(CMAKE_OBJCOPY "${TOOLCHAIN}/bin/riscv32-unknown-elf-objcopy")
set(CMAKE_OBJDUMP "${TOOLCHAIN}/bin/riscv32-unknown-elf-objdump")
set(SIZE "${TOOLCHAIN}/bin/riscv32-unknown-elf-size")
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

project(hello_world_dual C ASM)

# ── Paths ──
set(DRV ${CMAKE_SOURCE_DIR}/Drivers)
set(SOC ${DRV}/soc/HPM6200/HPM6280)
set(IP  ${DRV}/soc/HPM6200/ip)
set(LD  ${CMAKE_SOURCE_DIR}/ld)

# ── Compile flags ──
add_compile_options(
    -mabi=ilp32 -march=rv32imac_zicsr_zifencei
    -Wall -Wundef -Wno-format
    -fomit-frame-pointer -fno-builtin
    -ffunction-sections -fdata-sections
    -g
)
add_compile_options($<$<COMPILE_LANGUAGE:ASM>:-x$<SEMICOLON>assembler-with-cpp>)

# ── Defines ──
add_definitions(
    -DFLASH_XIP=1
    -DHPMSOC_HAS_HPMSDK_ACMP=y
    -DHPMSOC_HAS_HPMSDK_ADC16=y
    -DHPMSOC_HAS_HPMSDK_BACC=y
    -DHPMSOC_HAS_HPMSDK_BCFG=y
    -DHPMSOC_HAS_HPMSDK_BGPR=y
    -DHPMSOC_HAS_HPMSDK_BKEY=y
    -DHPMSOC_HAS_HPMSDK_BMON=y
    -DHPMSOC_HAS_HPMSDK_BPOR=y
    -DHPMSOC_HAS_HPMSDK_BSEC=y
    -DHPMSOC_HAS_HPMSDK_BUTN=y
    -DHPMSOC_HAS_HPMSDK_CRC=y
    -DHPMSOC_HAS_HPMSDK_DAC=y
    -DHPMSOC_HAS_HPMSDK_DMA=y
    -DHPMSOC_HAS_HPMSDK_DMAMUX=y
    -DHPMSOC_HAS_HPMSDK_GPIO=y
    -DHPMSOC_HAS_HPMSDK_GPIOM=y
    -DHPMSOC_HAS_HPMSDK_GPTMR=y
    -DHPMSOC_HAS_HPMSDK_HALL=y
    -DHPMSOC_HAS_HPMSDK_I2C=y
    -DHPMSOC_HAS_HPMSDK_IOC=y
    -DHPMSOC_HAS_HPMSDK_KEYM=y
    -DHPMSOC_HAS_HPMSDK_LIN=y
    -DHPMSOC_HAS_HPMSDK_MBX=y
    -DHPMSOC_HAS_HPMSDK_MCAN=y
    -DHPMSOC_HAS_HPMSDK_MCHTMR=y
    -DHPMSOC_HAS_HPMSDK_MONO=y
    -DHPMSOC_HAS_HPMSDK_MULTICORE=y
    -DHPMSOC_HAS_HPMSDK_OTP=y
    -DHPMSOC_HAS_HPMSDK_PCFG=y
    -DHPMSOC_HAS_HPMSDK_PGPR=y
    -DHPMSOC_HAS_HPMSDK_PLA=y
    -DHPMSOC_HAS_HPMSDK_PLIC=y
    -DHPMSOC_HAS_HPMSDK_PLICSW=y
    -DHPMSOC_HAS_HPMSDK_PLLCTLV2=y
    -DHPMSOC_HAS_HPMSDK_PMON=y
    -DHPMSOC_HAS_HPMSDK_PMP=y
    -DHPMSOC_HAS_HPMSDK_PPOR=y
    -DHPMSOC_HAS_HPMSDK_PSEC=y
    -DHPMSOC_HAS_HPMSDK_PTPC=y
    -DHPMSOC_HAS_HPMSDK_PWM=y
    -DHPMSOC_HAS_HPMSDK_QEI=y
    -DHPMSOC_HAS_HPMSDK_RNG=y
    -DHPMSOC_HAS_HPMSDK_RTC=y
    -DHPMSOC_HAS_HPMSDK_SDM=y
    -DHPMSOC_HAS_HPMSDK_SDP=y
    -DHPMSOC_HAS_HPMSDK_SPI=y
    -DHPMSOC_HAS_HPMSDK_SYNT=y
    -DHPMSOC_HAS_HPMSDK_SYSCTL=y
    -DHPMSOC_HAS_HPMSDK_TAMP=y
    -DHPMSOC_HAS_HPMSDK_TRGM=y
    -DHPMSOC_HAS_HPMSDK_TSNS=y
    -DHPMSOC_HAS_HPMSDK_UART=y
    -DHPMSOC_HAS_HPMSDK_USB=y
    -DHPMSOC_HAS_HPMSDK_WDG=y
)

# ── Include paths ──
include_directories(
    ${DRV}/arch
    ${DRV}/arch/riscv/l1c
    ${DRV}/arch/riscv/intc
    ${DRV}/boards/hpm6200evk
    ${SOC}
    ${IP}
    ${SOC}/toolchains
    ${SOC}/boot
    ${DRV}/drivers/inc
    ${DRV}/utils
    ${DRV}/components/debug_console
    ${CMAKE_BINARY_DIR}/generated
)

# ── SDK sources (static library) ──
set(SDK_SOURCES
    # SoC
    ${SOC}/system.c
    ${SOC}/hpm_sysctl_drv.c
    ${SOC}/hpm_clock_drv.c
    ${SOC}/hpm_otp_drv.c
    ${SOC}/boot/hpm_bootheader.c
    # Board
    ${DRV}/boards/hpm6200evk/board.c
    ${DRV}/boards/hpm6200evk/pinmux.c
    # Drivers
    ${DRV}/drivers/src/hpm_acmp_drv.c
    ${DRV}/drivers/src/hpm_adc16_drv.c
    ${DRV}/drivers/src/hpm_crc_drv.c
    ${DRV}/drivers/src/hpm_dac_drv.c
    ${DRV}/drivers/src/hpm_dma_drv.c
    ${DRV}/drivers/src/hpm_gpio_drv.c
    ${DRV}/drivers/src/hpm_gptmr_drv.c
    ${DRV}/drivers/src/hpm_i2c_drv.c
    ${DRV}/drivers/src/hpm_lin_drv.c
    ${DRV}/drivers/src/hpm_mcan_drv.c
    ${DRV}/drivers/src/hpm_mchtmr_drv.c
    ${DRV}/drivers/src/hpm_pcfg_drv.c
    ${DRV}/drivers/src/hpm_pla_drv.c
    ${DRV}/drivers/src/hpm_pllctlv2_drv.c
    ${DRV}/drivers/src/hpm_pmp_drv.c
    ${DRV}/drivers/src/hpm_ptpc_drv.c
    ${DRV}/drivers/src/hpm_pwm_drv.c
    ${DRV}/drivers/src/hpm_qei_drv.c
    ${DRV}/drivers/src/hpm_rng_drv.c
    ${DRV}/drivers/src/hpm_rtc_drv.c
    ${DRV}/drivers/src/hpm_sdm_drv.c
    ${DRV}/drivers/src/hpm_sdp_drv.c
    ${DRV}/drivers/src/hpm_spi_drv.c
    ${DRV}/drivers/src/hpm_tamp_drv.c
    ${DRV}/drivers/src/hpm_tsns_drv.c
    ${DRV}/drivers/src/hpm_uart_drv.c
    ${DRV}/drivers/src/hpm_usb_drv.c
    ${DRV}/drivers/src/hpm_wdg_drv.c
    # Arch
    ${DRV}/arch/riscv/l1c/hpm_l1c_drv.c
    # Components
    ${DRV}/components/debug_console/hpm_debug_console.c
    # Utils
    ${DRV}/utils/hpm_crc32.c
    ${DRV}/utils/hpm_ffssi.c
    ${DRV}/utils/hpm_sbrk.c
    ${DRV}/utils/hpm_swap.c
)

set(GCC_LIB_SOURCES
    ${SOC}/toolchains/trap.c
    ${SOC}/toolchains/reset.c
)

set(STARTUP_SOURCES
    ${SOC}/toolchains/gcc/start.S
    ${SOC}/toolchains/gcc/initfini.c
)

add_library(hpm_sdk_lib STATIC ${SDK_SOURCES})
add_library(hpm_sdk_gcc_lib STATIC ${GCC_LIB_SOURCES})
add_library(hpm_sdk_gcc_startup_lib STATIC ${STARTUP_SOURCES})

# ── Generate version header ──
file(WRITE ${CMAKE_BINARY_DIR}/generated/hpm_sdk_version.h
"/* Generated */\n"
"#ifndef HPM_SDK_VERSION_H\n"
"#define HPM_SDK_VERSION_H\n"
"#define SDK_VERSION(a,b,c) (((a) << 16) + ((b) << 8) + (c))\n"
"#define SDKVERSION          0x10B0000\n"
"#define SDK_VERSION_NUMBER  0x10B00\n"
"#define SDK_VERSION_MAJOR   1\n"
"#define SDK_VERSION_MINOR   11\n"
"#define SDK_PATCHLEVEL      0\n"
"#define SDK_VERSION_STRING  \"1.11.0\"\n"
"#define BUILD_VERSION\n"
"#endif\n"
)

# ── Linker flags ──
set(LD_FLAGS
    -static -nostartfiles
    -Wl,--gc-sections -Wl,--print-memory-usage
    --specs=nano.specs
    -Wl,-u,_printf_float -Wl,-u,_scanf_float
    -mabi=ilp32 -march=rv32imac_zicsr_zifencei
)
set(CORE0_LD_FLAGS
    -Wl,--defsym=_heap_size=0x4000
    -Wl,--defsym=_stack_size=0x4000
    -Wl,--defsym=_flash_size=16M
    -Wl,--defsym=_noncacheable_size=128K
)
set(CORE1_LD_FLAGS
    -Wl,--defsym=_heap_size=0x4000
    -Wl,--defsym=_stack_size=0x4000
)

# ── Phase 1: Core1 (Flash XIP at 0x80400000) ──
set(CORE0_SOURCES
    Core0/Src/main.c
    common/multicore_common.c
)
set(CORE1_SOURCES
    Core1/Src/main.c
)

set(CORE0_LINKER ${SOC}/toolchains/gcc/flash_xip.ld)
set(CORE1_LINKER ${LD}/flash_xip_core1.ld)

# Core1 executable
add_executable(core1_elf ${CORE1_SOURCES})
target_include_directories(core1_elf PRIVATE ${CMAKE_SOURCE_DIR}/common)
target_link_options(core1_elf PRIVATE
    ${LD_FLAGS} ${CORE1_LD_FLAGS}
    -Wl,-Map=${CMAKE_BINARY_DIR}/core1.map
    -Wl,--whole-archive
        $<TARGET_FILE:hpm_sdk_gcc_startup_lib>
        $<TARGET_FILE:hpm_sdk_gcc_lib>
        $<TARGET_FILE:hpm_sdk_lib>
    -Wl,--no-whole-archive
    -T ${CORE1_LINKER}
)
set_target_properties(core1_elf PROPERTIES
    OUTPUT_NAME demo
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/core1_output
    SUFFIX .elf
)
add_dependencies(core1_elf hpm_sdk_lib hpm_sdk_gcc_lib hpm_sdk_gcc_startup_lib)

# ── Phase 2: Core0 (Flash XIP at 0x80000000) ──
add_executable(core0_elf ${CORE0_SOURCES})
target_include_directories(core0_elf PRIVATE ${CMAKE_SOURCE_DIR}/common)
target_link_options(core0_elf PRIVATE
    ${LD_FLAGS} ${CORE0_LD_FLAGS}
    -Wl,-Map=${CMAKE_BINARY_DIR}/core0.map
    -Wl,--whole-archive
        $<TARGET_FILE:hpm_sdk_gcc_startup_lib>
        $<TARGET_FILE:hpm_sdk_gcc_lib>
        $<TARGET_FILE:hpm_sdk_lib>
    -Wl,--no-whole-archive
    -T ${CORE0_LINKER}
)
set_target_properties(core0_elf PROPERTIES
    OUTPUT_NAME demo
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/output
    SUFFIX .elf
)
add_dependencies(core0_elf hpm_sdk_lib hpm_sdk_gcc_lib hpm_sdk_gcc_startup_lib)

# ── Post-build: hex + bin + size ──
foreach(TARGET core0_elf core1_elf)
    add_custom_command(TARGET ${TARGET} POST_BUILD
        COMMAND ${CMAKE_OBJCOPY} -Oihex $<TARGET_FILE:${TARGET}> $<TARGET_FILE:${TARGET}>.hex
        COMMAND ${CMAKE_OBJCOPY} -Obinary $<TARGET_FILE:${TARGET}> $<TARGET_FILE:${TARGET}>.bin
        COMMAND ${SIZE} $<TARGET_FILE:${TARGET}>
        COMMENT "Generating hex and bin for ${TARGET}"
    )
endforeach()
