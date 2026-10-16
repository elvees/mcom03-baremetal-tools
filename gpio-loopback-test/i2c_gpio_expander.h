// SPDX-License-Identifier: MIT
// Copyright 2026 RnD Center "ELVEES", JSC

#ifndef I2C_GPIO_EXPANDER_H
#define I2C_GPIO_EXPANDER_H

#include <stdint.h>
#include <stdbool.h>

struct i2c_expander_regmap {
	uint8_t input[2];
	uint8_t output[2];
	uint8_t config[2];
	uint8_t polarity[2]; // This field doesn't used in the current implementation
	uint8_t num_ports;
	uint8_t pins_per_port;
};

struct i2c_expander_dev {
	struct i2c *i2c;
	uint8_t i2c_addr;
	const struct i2c_expander_regmap *regmap;
};

bool i2c_expander_pin_set(const struct i2c_expander_dev *dev, uint8_t pin, bool value);

bool i2c_expander_pin_get(const struct i2c_expander_dev *dev, uint8_t pin);

bool i2c_expander_pin_set_direction(const struct i2c_expander_dev *dev, uint8_t pin, uint8_t direction);

#endif
