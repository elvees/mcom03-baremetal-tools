// SPDX-License-Identifier: MIT
// Copyright 2026 RnD Center "ELVEES", JSC

#ifndef RPI_GPIO_H
#define RPI_GPIO_H

#include <stdint.h>
#include <stdbool.h>

#include <mfbsp.h>
#include "i2c_gpio_expander.h"

enum gpio_phy_connection_type {
	GPIO_PHY_TYPE_UNUSED,
	GPIO_PHY_TYPE_CPU_GPIO,
	GPIO_PHY_TYPE_I2C_GPIO_EXPANDER,
	GPIO_PHY_TYPE_MFBSP,
};

enum rpi_gpio {
	RPI_GPIO0,
	RPI_GPIO1,
	RPI_GPIO2,
	RPI_GPIO3,
	RPI_GPIO4,
	RPI_GPIO5,
	RPI_GPIO6,
	RPI_GPIO7,
	RPI_GPIO8,
	RPI_GPIO9,
	RPI_GPIO10,
	RPI_GPIO11,
	RPI_GPIO12,
	RPI_GPIO13,
	RPI_GPIO14,
	RPI_GPIO15,
	RPI_GPIO16,
	RPI_GPIO17,
	RPI_GPIO18,
	RPI_GPIO19,
	RPI_GPIO20,
	RPI_GPIO21,
	RPI_GPIO22,
	RPI_GPIO23,
	RPI_GPIO24,
	RPI_GPIO25,
	RPI_GPIO26,
	RPI_GPIO27,
	RPI_GPIO_TOTAL
};

enum board_type {
	ELV_MC03_SMARC_r3_0_0__ELV_SMARC_CB_r3_3_0,
	ELV_MC03_Q7_r3_3_0__ELV_Q7_CB_r3_3_0,
	BOARD_TYPE_DEFAULT_VALUE,
};

extern enum board_type board_type;

#define PHY_TYPE_UNUSED()                     \
	{                                     \
		.type = GPIO_PHY_TYPE_UNUSED, \
	}

#define PHY_TYPE_CPU_GPIO(b, bk, p)             \
	{                                       \
		.type = GPIO_PHY_TYPE_CPU_GPIO, \
		.conn.cpu_gpio = {              \
			.base = (b),            \
			.bank = (bk),           \
			.pin = (p)              \
		}                               \
	}

#define PHY_TYPE_I2C_EXPANDER_GPIO(d, p)                 \
	{                                                \
		.type = GPIO_PHY_TYPE_I2C_GPIO_EXPANDER, \
		.conn.i2c_expander = {                   \
			.dev = (d),                      \
			.pin = (p)                       \
		}                                        \
	}

#define PHY_TYPE_MFBSP_GPIO(m, p)            \
	{                                    \
		.type = GPIO_PHY_TYPE_MFBSP, \
		.conn.mfbsp = {              \
			.dev = (m),          \
			.pin = (p),          \
		}                            \
	}

struct i2c_expander_cfg {
	const struct i2c_expander_dev *dev;
	uint32_t pin;
};

struct cpu_gpio_cfg {
	uint32_t base;
	uint32_t bank;
	uint32_t pin;
};

struct mfbsp_cfg {
	struct mfbsp *dev;
	enum mfbsp_pins pin;
};

struct gpio_pin_binding {
	enum gpio_phy_connection_type type;
	union {
		struct i2c_expander_cfg i2c_expander;
		struct cpu_gpio_cfg cpu_gpio;
		struct mfbsp_cfg mfbsp;
	} conn;
};

/*
 * Sets the level of particular pin on GPIO.
 */
void rpi_gpio_set_value(const struct gpio_pin_binding *bindings, enum rpi_gpio pin, bool value);

/*
 * Reads the level of particular pin on GPIO.
 * @return true or false
 */
bool rpi_gpio_get_value(const struct gpio_pin_binding *bindings, enum rpi_gpio pin);

/*
 * Sets direction of pin. It can be in two state OUT and IN.
 */
void rpi_gpio_set_direction(const struct gpio_pin_binding *bindings, enum rpi_gpio pin, uint8_t dir);

/*
 * Configures all existed GPIO pins into GPIO mode GPIO_FUNC_GPIO.
 * In some cases that pins may be configured as GPIO_FUNC_PERIPH.
 */
void rpi_gpio_configure_function(const struct gpio_pin_binding *bindings);

/*
 * Return right bindings for combination of compute module and carrier board.
 * @returns Array of RPI_GPIO_TOTAL elements that contains binding for each pin.
 */
const struct gpio_pin_binding *rpi_gpio_get_bindings();

#endif
