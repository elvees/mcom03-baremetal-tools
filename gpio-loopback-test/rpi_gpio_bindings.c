// SPDX-License-Identifier: MIT
// Copyright 2026 RnD Center "ELVEES", JSC

/*
 * RPi GPIO bindings per carrier board / compute module combination.
 *
 * The physical lines connecting the main CPU to the RPi GPIO depend on
 * the particular compute module and carrier board - both their models
 * and their revisions - many such combinations are possible.
 * The mapping is therefore described per configuration rather than
 * assumed to be fixed.
 */

#include "rpi_gpio.h"

#include <stddef.h>

#include <gpio.h>
#include <i2c.h>

static const struct i2c_expander_regmap i2c_exp_regmap = {
	.input = { 0x00, 0x01 },
	.output = { 0x02, 0x03 },
	.config = { 0x06, 0x07 },
	.polarity = { 0 }, // Not used now
	.pins_per_port = 8,
	.num_ports = 2
};

static const struct i2c_expander_dev i2c_exp_dev = {
	.i2c = I2C3,
	.i2c_addr = 0x20,
	.regmap = &i2c_exp_regmap
};

/*
 * ELV-MC03-SMARC r3.0.0 + ELV-SMARC-CB r3.3.0
 */
static const struct gpio_pin_binding
	rpi_gpio_mc03_smarc_r3_0_0__smarc_cb_r3_3_0[RPI_GPIO_TOTAL] = {
		[RPI_GPIO0] = PHY_TYPE_CPU_GPIO(GPIO0, GPIO_BANK_D, 4),
		[RPI_GPIO1] = PHY_TYPE_CPU_GPIO(GPIO0, GPIO_BANK_D, 3),
		[RPI_GPIO2] = PHY_TYPE_CPU_GPIO(GPIO1, GPIO_BANK_A, 1),
		[RPI_GPIO3] = PHY_TYPE_CPU_GPIO(GPIO1, GPIO_BANK_A, 0),
		[RPI_GPIO4] = PHY_TYPE_I2C_EXPANDER_GPIO(&i2c_exp_dev, 0),
		[RPI_GPIO5] = PHY_TYPE_I2C_EXPANDER_GPIO(&i2c_exp_dev, 4), // GPIO EXPANDER - GPIO9_3V3
		[RPI_GPIO6] = PHY_TYPE_I2C_EXPANDER_GPIO(&i2c_exp_dev, 6), // GPIO EXPANDER - GPIO11_3V3
		[RPI_GPIO7] = PHY_TYPE_CPU_GPIO(GPIO0, GPIO_BANK_C, 5),
		[RPI_GPIO8] = PHY_TYPE_CPU_GPIO(GPIO0, GPIO_BANK_C, 4),
		[RPI_GPIO9] = PHY_TYPE_CPU_GPIO(GPIO0, GPIO_BANK_C, 2),
		[RPI_GPIO10] = PHY_TYPE_CPU_GPIO(GPIO0, GPIO_BANK_C, 1),
		[RPI_GPIO11] = PHY_TYPE_CPU_GPIO(GPIO0, GPIO_BANK_C, 0),
		[RPI_GPIO12] = PHY_TYPE_CPU_GPIO(GPIO1, GPIO_BANK_D, 5),
		[RPI_GPIO13] = PHY_TYPE_CPU_GPIO(GPIO1, GPIO_BANK_D, 1),
		[RPI_GPIO14] = PHY_TYPE_CPU_GPIO(GPIO0, GPIO_BANK_D, 0),
		[RPI_GPIO15] = PHY_TYPE_CPU_GPIO(GPIO0, GPIO_BANK_B, 7),
		[RPI_GPIO16] = PHY_TYPE_CPU_GPIO(GPIO1, GPIO_BANK_A, 6),
		[RPI_GPIO17] = PHY_TYPE_CPU_GPIO(GPIO0, GPIO_BANK_A, 0),
		[RPI_GPIO18] = PHY_TYPE_MFBSP_GPIO(MFBSP1, MFBSP_LCLK), // MFBSP1_LCLK
		[RPI_GPIO19] = PHY_TYPE_MFBSP_GPIO(MFBSP1, MFBSP_LDAT1), // MFBSP1_LDAT[1]
		[RPI_GPIO20] = PHY_TYPE_MFBSP_GPIO(MFBSP1, MFBSP_LDAT2), // MFBSP1_LDAT[2]
		[RPI_GPIO21] = PHY_TYPE_MFBSP_GPIO(MFBSP1, MFBSP_LDAT3), // MFBSP1_LDAT[3]
		[RPI_GPIO22] = PHY_TYPE_I2C_EXPANDER_GPIO(&i2c_exp_dev, 3), // GPIO EXPANDER - GPIO8_3V3
		[RPI_GPIO23] = PHY_TYPE_I2C_EXPANDER_GPIO(&i2c_exp_dev, 5), // GPIO EXPANDER - GPIO10_3V3
		[RPI_GPIO24] = PHY_TYPE_CPU_GPIO(GPIO1, GPIO_BANK_C, 1),
		[RPI_GPIO25] = PHY_TYPE_CPU_GPIO(GPIO0, GPIO_BANK_D, 5),
		[RPI_GPIO26] = PHY_TYPE_CPU_GPIO(GPIO1, GPIO_BANK_C, 0),
		[RPI_GPIO27] = PHY_TYPE_I2C_EXPANDER_GPIO(&i2c_exp_dev, 2), // GPIO EXPANDER - GPIO7_3V3
	};

/*
 * ELV-MC03-Q7 r3.3.0 + ELV-Q7-CB r3.3.0
 */
static const struct gpio_pin_binding
	rpi_gpio_mc03_q7_r3_3_0__q7_cb_r3_3_0[RPI_GPIO_TOTAL] = {
		[RPI_GPIO0] = PHY_TYPE_UNUSED(),
		[RPI_GPIO1] = PHY_TYPE_UNUSED(),
		[RPI_GPIO2] = PHY_TYPE_CPU_GPIO(GPIO1, GPIO_BANK_A, 1),
		[RPI_GPIO3] = PHY_TYPE_CPU_GPIO(GPIO1, GPIO_BANK_A, 0),
		[RPI_GPIO4] = PHY_TYPE_CPU_GPIO(GPIO1, GPIO_BANK_C, 3),
		[RPI_GPIO5] = PHY_TYPE_CPU_GPIO(GPIO1, GPIO_BANK_C, 6),
		[RPI_GPIO6] = PHY_TYPE_CPU_GPIO(GPIO1, GPIO_BANK_C, 0),
		/* ----------- Connected through QSPI1 ---------------
		 * Pins are physically routed to QSPI1.
		 * TODO: Evaluate implementing control via the QSPI1 subsystem.
		 */
		[RPI_GPIO7] = PHY_TYPE_UNUSED(),
		[RPI_GPIO8] = PHY_TYPE_UNUSED(),
		[RPI_GPIO9] = PHY_TYPE_UNUSED(),
		[RPI_GPIO10] = PHY_TYPE_UNUSED(),
		[RPI_GPIO11] = PHY_TYPE_UNUSED(),
		// ---------------------------------------------------
		[RPI_GPIO12] = PHY_TYPE_CPU_GPIO(GPIO1, GPIO_BANK_D, 4),
		[RPI_GPIO13] = PHY_TYPE_UNUSED(),
		[RPI_GPIO14] = PHY_TYPE_CPU_GPIO(GPIO0, GPIO_BANK_B, 1),
		[RPI_GPIO15] = PHY_TYPE_CPU_GPIO(GPIO0, GPIO_BANK_B, 0),
		[RPI_GPIO16] = PHY_TYPE_UNUSED(),
		[RPI_GPIO17] = PHY_TYPE_CPU_GPIO(GPIO1, GPIO_BANK_D, 1),
		[RPI_GPIO18] = PHY_TYPE_UNUSED(),
		[RPI_GPIO19] = PHY_TYPE_UNUSED(),
		[RPI_GPIO20] = PHY_TYPE_UNUSED(),
		[RPI_GPIO21] = PHY_TYPE_UNUSED(),
		[RPI_GPIO22] = PHY_TYPE_CPU_GPIO(GPIO0, GPIO_BANK_B, 6),
		[RPI_GPIO23] = PHY_TYPE_CPU_GPIO(GPIO1, GPIO_BANK_C, 2),
		[RPI_GPIO24] = PHY_TYPE_CPU_GPIO(GPIO0, GPIO_BANK_A, 0),
		[RPI_GPIO25] = PHY_TYPE_UNUSED(),
		[RPI_GPIO26] = PHY_TYPE_CPU_GPIO(GPIO1, GPIO_BANK_C, 1),
		[RPI_GPIO27] = PHY_TYPE_CPU_GPIO(GPIO0, GPIO_BANK_B, 4)
	};

enum board_type board_type = BOARD_TYPE_DEFAULT_VALUE;

const struct gpio_pin_binding *rpi_gpio_get_bindings()
{
	switch (board_type) {
	case ELV_MC03_SMARC_r3_0_0__ELV_SMARC_CB_r3_3_0:
		return rpi_gpio_mc03_smarc_r3_0_0__smarc_cb_r3_3_0;
	case ELV_MC03_Q7_r3_3_0__ELV_Q7_CB_r3_3_0:
		return rpi_gpio_mc03_q7_r3_3_0__q7_cb_r3_3_0;
	default:
		return NULL;
	}
}
