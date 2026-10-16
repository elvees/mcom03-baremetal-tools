// SPDX-License-Identifier: MIT
// Copyright 2026 RnD Center "ELVEES", JSC

#include "i2c_gpio_expander.h"

#include <i2c.h>
#include <gpio.h>

bool i2c_expander_pin_set(const struct i2c_expander_dev *dev, uint8_t pin, bool value)
{
	const struct i2c_expander_regmap *regmap = dev->regmap;
	uint8_t port = pin / regmap->pins_per_port;
	uint8_t bit_num = pin % regmap->pins_per_port;
	uint8_t reg = regmap->output[port];

	uint8_t val;

	i2c_read(dev->i2c, dev->i2c_addr, reg, 1, &val, 1);
	if (value)
		val |= BIT(bit_num);
	else
		val &= ~BIT(bit_num);

	return i2c_write(dev->i2c, dev->i2c_addr, reg, 1, &val, 1);
}

bool i2c_expander_pin_get(const struct i2c_expander_dev *dev, uint8_t pin)
{
	const struct i2c_expander_regmap *regmap = dev->regmap;
	uint8_t port = pin / regmap->pins_per_port;
	uint8_t bit_num = pin % regmap->pins_per_port;
	uint8_t reg = regmap->input[port];

	uint8_t val;

	i2c_read(dev->i2c, dev->i2c_addr, reg, 1, &val, 1);

	return (val >> bit_num) & 1;
}

bool i2c_expander_pin_set_direction(const struct i2c_expander_dev *dev, uint8_t pin, uint8_t direction)
{
	const struct i2c_expander_regmap *regmap = dev->regmap;
	uint8_t port = pin / regmap->pins_per_port;
	uint8_t bit_num = pin % regmap->pins_per_port;
	uint8_t reg = regmap->config[port];

	uint8_t val;

	i2c_read(dev->i2c, dev->i2c_addr, reg, 1, &val, 1);
	if (direction == GPIO_DIR_IN)
		val |= BIT(bit_num);
	else
		val &= ~BIT(bit_num);

	return i2c_write(dev->i2c, dev->i2c_addr, reg, 1, &val, 1);
}
