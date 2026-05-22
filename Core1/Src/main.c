#include "board.h"
#include "hpm_uart_drv.h"
#include "hpm_misc.h"

#define PRINT_PERIOD_IN_MS 700

static void uart0_putc(char c)
{
    uart_write_byte(HPM_UART0, (uint8_t)c);
    while (!uart_check_status(HPM_UART0, uart_stat_transmitter_empty)) {
    }
}

int main(void)
{
    board_init_core1();

    while (1) {
        uart0_putc('B');
        board_delay_ms(PRINT_PERIOD_IN_MS);
    }

    return 0;
}
