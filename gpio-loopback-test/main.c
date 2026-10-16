// SPDX-License-Identifier: MIT
// Copyright 2026 RnD Center "ELVEES", JSC

#include "regs.h"
#include "uart.h"
#include "gpio.h"

#include "rpi_gpio.h"
#include "tap.h"
#include "board_config.h"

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

	REG(LSP1_URB_GPIO1_V18) = 0x1;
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

int main()
{
	init_hw();
	uart_init(UART0, XTI_FREQUENCY, 115200);

	const struct board_test_config *cfg = board_get_test_config(board_type);
	if (!cfg) {
		uart_printf(UART0, "ERROR: Unknown or missing board type!\n");
		goto error_infitite_loop;
	}

	if (cfg->init_board)
		cfg->init_board();

	tap_run(cfg->cases, cfg->cases_count);

error_infitite_loop:
	while (1) {
		for (volatile int i = 0; i < 10000; i++) {
			asm volatile("nop");
		}
	}

	return 0;
}
