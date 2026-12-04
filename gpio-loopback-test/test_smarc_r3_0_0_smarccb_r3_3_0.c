// SPDX-License-Identifier: MIT
// Copyright 2026 RnD Center "ELVEES", JSC

#include "test_gpio_loopback.h"

#include <stddef.h>
#include <regs.h>
#include <i2c.h>
#include <delay.h>

#include "board_config.h"

static const struct test_rpi_gpio_loopback_arg
	test_gpio_loopback_args_smarc_r3_0_0_smarccb_r3_3_0[] = {
		{ RPI_GPIO2, RPI_GPIO14, true, NULL },
		{ RPI_GPIO14, RPI_GPIO2, true, NULL },

		{ RPI_GPIO4, RPI_GPIO17, true, NULL },
		{ RPI_GPIO17, RPI_GPIO4, true, NULL },

		{ RPI_GPIO3, RPI_GPIO15, true, NULL },
		{ RPI_GPIO15, RPI_GPIO3, true, NULL },

		{ RPI_GPIO27, RPI_GPIO18, true, NULL },
		{ RPI_GPIO18, RPI_GPIO27, true, NULL },

		{ RPI_GPIO22, RPI_GPIO23, true, NULL },
		{ RPI_GPIO23, RPI_GPIO22, true, NULL },

		{ RPI_GPIO24, RPI_GPIO8, true, NULL },
		{ RPI_GPIO8, RPI_GPIO24, true, NULL },

		{ RPI_GPIO10, RPI_GPIO9, true, NULL },
		{ RPI_GPIO9, RPI_GPIO10, true, NULL },

		{ RPI_GPIO11, RPI_GPIO7, true, NULL },
		{ RPI_GPIO7, RPI_GPIO11, true, NULL },

		{ RPI_GPIO25, RPI_GPIO5, true, NULL },
		{ RPI_GPIO5, RPI_GPIO25, true, NULL },

		{ RPI_GPIO0, RPI_GPIO1, true, NULL },
		{ RPI_GPIO1, RPI_GPIO0, true, NULL },

		{ RPI_GPIO6, RPI_GPIO12, true, NULL },
		{ RPI_GPIO12, RPI_GPIO6, true, NULL },

		{ RPI_GPIO13, RPI_GPIO19, true, NULL },
		{ RPI_GPIO19, RPI_GPIO13, true,
		  "RPI_GPIO13 connected through one-way level shifter" },

		{ RPI_GPIO26, RPI_GPIO16, true, NULL },
		{ RPI_GPIO16, RPI_GPIO26, true, NULL },

		{ RPI_GPIO20, RPI_GPIO21, true, NULL },
		{ RPI_GPIO21, RPI_GPIO20, true, NULL },
	};

static const struct tap_case tap_cases_smarc_r3_0_0_smarccb_r3_3_0[] = {
	{
		.name = "rpi_gpio_loopback",
		.tap_test_fn = test_rpi_gpio_loopback,
		.args = test_gpio_loopback_args_smarc_r3_0_0_smarccb_r3_3_0,
		.args_count = ARRAY_LENGTH(test_gpio_loopback_args_smarc_r3_0_0_smarccb_r3_3_0),
		.arg_size = sizeof(struct test_rpi_gpio_loopback_arg),
	},
};

// This doing according datasheet on ES8327
static void switch_intout_to_hi_z_mode_on_es8327()
{
	uint8_t hiz_mode = 0xf;
	i2c_init(I2C1, I2C_STANDARD_SPEED, XTI_FREQUENCY);
	i2c_pads_cfg(1);
	mdelay(100);
	i2c_write(I2C1, 0x18, 0x59, 1, &hiz_mode, 1);
}

static void init_board_smarc_r3_0_0_smarccb_r3_3_0(void)
{
	/*
	 * ELV-MC03-SMARC r3.0.0 supplies GPIO1 with 1v8
	 */
	REG(LSP1_URB_GPIO1_V18) = 0x1;

	REG(LSP0_UCG_CTRL6) = 0x2; // GPIO0_DBCLK CLK_EN
	REG(LSP1_UCG_CTRL3) = 0x2; // I2C3_CLK CLK_EN
	REG(LSP1_UCG_CTRL1) = 0x2; // I2C1_CLK CLK_EN
	REG(SERVICE_UCG_CTRL6) = 0x2; // MFBSP1_CLK CLK_EN

	i2c_init(I2C3, I2C_FAST_SPEED, XTI_FREQUENCY);
	i2c_pads_cfg(3);

	mfbsp_set_mode(MFBSP1, MFBSP_MODE_GPIO);

	switch_intout_to_hi_z_mode_on_es8327();

	const struct gpio_pin_binding *bind = rpi_gpio_get_bindings();
	rpi_gpio_configure_function(bind);
}

const struct board_test_config board_test_config_smarc_r3_0_0_smarccb_r3_3_0 = {
	.board = ELV_MC03_SMARC_r3_0_0__ELV_SMARC_CB_r3_3_0,
	.init_board = init_board_smarc_r3_0_0_smarccb_r3_3_0,
	.cases = tap_cases_smarc_r3_0_0_smarccb_r3_3_0,
	.cases_count = ARRAY_LENGTH(tap_cases_smarc_r3_0_0_smarccb_r3_3_0),
};
