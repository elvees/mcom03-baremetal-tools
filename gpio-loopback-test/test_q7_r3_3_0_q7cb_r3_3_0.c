// SPDX-License-Identifier: MIT
// Copyright 2026 RnD Center "ELVEES", JSC

#include "test_gpio_loopback.h"

#include "regs.h"

#include "board_config.h"

static const struct test_rpi_gpio_loopback_arg
	test_gpio_loopback_arg_q7_r3_3_0_q7cb_r3_3_0[] = {
		{ RPI_GPIO2, RPI_GPIO14, true, NULL },
		{ RPI_GPIO14, RPI_GPIO2, true, NULL },

		{ RPI_GPIO3, RPI_GPIO15, true, NULL },
		{ RPI_GPIO15, RPI_GPIO3, true, NULL },

		{ RPI_GPIO4, RPI_GPIO17, true, NULL },
		{ RPI_GPIO17, RPI_GPIO4, true, NULL },

		{ RPI_GPIO27, RPI_GPIO22, true, NULL },
		{ RPI_GPIO22, RPI_GPIO27, true, NULL },

		{ RPI_GPIO23, RPI_GPIO24, true, NULL },
		{ RPI_GPIO24, RPI_GPIO23, true, NULL },

		{ RPI_GPIO6, RPI_GPIO12, true, NULL },
		{ RPI_GPIO12, RPI_GPIO6, true, NULL },

		{ RPI_GPIO5, RPI_GPIO26, true, NULL },
		{ RPI_GPIO26, RPI_GPIO5, true, NULL },
	};

static const struct tap_case tap_cases_q7_r3_3_0_q7cb_r3_3_0[] = {
	{
		.name = "rpi_gpio_loopback",
		.tap_test_fn = test_rpi_gpio_loopback,
		.args = test_gpio_loopback_arg_q7_r3_3_0_q7cb_r3_3_0,
		.args_count = ARRAY_LENGTH(test_gpio_loopback_arg_q7_r3_3_0_q7cb_r3_3_0),
		.arg_size = sizeof(struct test_rpi_gpio_loopback_arg),
	},
};

static void init_board_q7_r3_3_0_q7cb_r3_3_0(void)
{
	/*
	 * ELV-MC03-Q7 r3.3.0 supplies GPIO1 with 3v3
	 */
	REG(LSP1_URB_GPIO1_V18) = 0x0;

	REG(LSP0_UCG_CTRL6) = 0x2; // GPIO0_DBCLK CLK_EN

	const struct gpio_pin_binding *bind = rpi_gpio_get_bindings();
	rpi_gpio_configure_function(bind);
}

const struct board_test_config board_test_config_q7_r3_3_0_q7cb_r3_3_0 = {
	.board = ELV_MC03_Q7_r3_3_0__ELV_Q7_CB_r3_3_0,
	.init_board = init_board_q7_r3_3_0_q7cb_r3_3_0,
	.cases = tap_cases_q7_r3_3_0_q7cb_r3_3_0,
	.cases_count = ARRAY_LENGTH(tap_cases_q7_r3_3_0_q7cb_r3_3_0),
};
