#include <stdio.h>
#include "board.h"
#include "hpm_debug_console.h"
#include "hpm_uart_drv.h"
#include "hpm_misc.h"
#include "multicore_common.h"

#define LED_FLASH_PERIOD_IN_MS 300
#define PRINT_PERIOD_IN_MS 500
#define CORE1_FLASH_XIP_START 0x80400000

static void uart0_putc(char c)
{
    uart_write_byte(HPM_UART0, (uint8_t)c);
    while (!uart_check_status(HPM_UART0, uart_stat_transmitter_empty)) {
    }
}

int main(void)
{
    board_init();
    board_init_led_pins();
    board_timer_create(LED_FLASH_PERIOD_IN_MS, board_led_toggle);

    printf("Releasing core1 at 0x%08x\n", CORE1_FLASH_XIP_START);
    multicore_release_cpu(HPM_CORE1, CORE1_FLASH_XIP_START);
    printf("Core1 released\n");

    while (1) {
        uart0_putc('A');
        board_delay_ms(PRINT_PERIOD_IN_MS);
    }

    return 0;
}
