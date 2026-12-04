// SPDX-License-Identifier: MIT
// Copyright 2026 RnD Center "ELVEES", JSC

#include "regs.h"
#include "uart.h"
#include "gpio.h"

#include "rpi_gpio.h"
#include "tap.h"
#include "board_config.h"

enum halt_reason {
	HALT_TEST_DONE = 0,
	HALT_UNKNOWN_BOARD = 0xDEAD0001,
};

unsigned long __stack_chk_guard;
void __stack_chk_fail(void)
{
}

static void setup_lsperiph1_subs()
{
	REG(LSPERIPH1_SUBS_PPOLICY) = PP_ON; // Enable LSPERIPH1
	REG(TOP_CLKGATE) |= BIT(6); // Enable clock to LSPERIPH1
	while ((REG(LSPERIPH1_SUBS_PSTATUS) & 0x1f) != PP_ON) {
	}
	REG(LSP1_URB_PLL) = 0; // Turn PLL to bypass mode
	REG(LSP1_UCG_CTRL4) = 0x2; // GPIO1_DBCLK CLK_EN
	REG(LSP1_UCG_CTRL6) = 0x2; // UART_CLK CLK_EN
}

static void setup_lsperiph0_subs()
{
	REG(LSPERIPH0_SUBS_PPOLICY) = PP_ON;
	REG(TOP_CLKGATE) |= BIT(5); // Enable clock to LSPERIPH0
	while ((REG(LSPERIPH0_SUBS_PSTATUS) & 0x1f) != PP_ON) {
	}
	REG(LSP0_URB_PLL) = 0; // Turn PLL to bypass mode
}

static void setup_service_subs()
{
	REG(SERVICE_URB_PLL) = 0;
}

static void init_hw()
{
	setup_lsperiph0_subs();
	setup_lsperiph1_subs();
	setup_service_subs();
	// Set uart output gpio to GPIO_FUNC_PERIPH
	gpio_set_function_mask(GPIO1, GPIO_BANK_B, BIT(6) | BIT(7), GPIO_FUNC_PERIPH);
}

/*
 * Idle loop to prevent undefined behavior after main() returns.
 * Serves as a breakpoint target to return control to the MDB debugger.
 */
__attribute__((noinline, noclone, noreturn, optimize("O0"))) void halt_forever(enum halt_reason reason)
{
	(void)reason; // This is explicit use, to avoid optimizations.
	while (1)
		__asm__ volatile("nop" ::: "memory");
}

int main()
{
	init_hw();
	uart_init(UART0, XTI_FREQUENCY, 115200);

	const struct board_test_config *cfg = board_get_test_config(board_type);
	if (!cfg) {
		/*
		 * Since UART0 is routed through GPIO1 and its operation voltage
		 * is configured per board inside init_board(), UART0 might not
		 * work here. Try printing anyway, and pass the error code to
		 * the debugger via halt_forever().
		 */
		uart_printf(UART0, "ERROR: Unknown or missing board type!\n");
		halt_forever(HALT_UNKNOWN_BOARD);
	}

	if (cfg->init_board)
		cfg->init_board();

	tap_run(cfg->cases, cfg->cases_count);

	halt_forever(HALT_TEST_DONE);
}
