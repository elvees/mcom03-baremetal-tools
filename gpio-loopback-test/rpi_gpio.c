// SPDX-License-Identifier: MIT
// Copyright 2026 RnD Center "ELVEES", JSC

#include "rpi_gpio.h"

#include <stdbool.h>
#include <stddef.h>

#include "regs.h"
#include "uart.h"
#include "gpio.h"
#include "delay.h"

struct gpio_ops {
	void (*set_value)(const struct gpio_pin_binding *b, bool value);
	bool (*get_value)(const struct gpio_pin_binding *b);
	void (*set_direction)(const struct gpio_pin_binding *b, uint8_t value);
};

static void gpio1_set_reviever(uint32_t bank, uint32_t pin_num, bool enable)
{
	uint32_t offset = LSP1_URB_PAD_CTR(bank, pin_num);
	if (enable)
		REG(offset) |= PAD_CTL_E;
	else
		REG(offset) &= ~PAD_CTL_E;
}

/* --- Callbacks for MFBSP --- */

static void mfbsp_gpio_set_value(const struct gpio_pin_binding *binding, bool value)
{
	const struct mfbsp_cfg *mfbsp_gpio = &binding->conn.mfbsp;
	mfbsp_gpio_set_pin_value(mfbsp_gpio->dev, mfbsp_gpio->pin, value);
}

static bool mfbsp_gpio_get_value(const struct gpio_pin_binding *binding)
{
	const struct mfbsp_cfg *mfbsp_gpio = &binding->conn.mfbsp;
	return mfbsp_gpio_get_pin_value(mfbsp_gpio->dev, mfbsp_gpio->pin);
}

static void mfbsp_gpio_set_direction(const struct gpio_pin_binding *binding, uint8_t dir)
{
	const struct mfbsp_cfg *mfbsp_gpio = &binding->conn.mfbsp;
	mfbsp_gpio_set_pin_dir(mfbsp_gpio->dev, mfbsp_gpio->pin, dir);
}

/* --- Callbacks for CPU GPIO --- */

static void cpu_gpio_set_value(const struct gpio_pin_binding *binding, bool value)
{
	const struct cpu_gpio_cfg *gpio_cpu = &binding->conn.cpu_gpio;
	gpio_set_value(gpio_cpu->base, gpio_cpu->bank, gpio_cpu->pin, value);
}

static bool cpu_gpio_get_value(const struct gpio_pin_binding *binding)
{
	const struct cpu_gpio_cfg *gpio_cpu = &binding->conn.cpu_gpio;
	return gpio_get_value(gpio_cpu->base, gpio_cpu->bank, gpio_cpu->pin);
}

static void cpu_gpio_set_direction(const struct gpio_pin_binding *binding, uint8_t dir)
{
	const struct cpu_gpio_cfg *gpio_cpu = &binding->conn.cpu_gpio;
	// We need manually turn on/off receiver mode on GPIO1
	if (gpio_cpu->base == GPIO1)
		gpio1_set_reviever(gpio_cpu->bank, gpio_cpu->pin, dir == GPIO_DIR_IN);
	gpio_set_direction(gpio_cpu->base, gpio_cpu->bank, gpio_cpu->pin, dir);
}

/* --- Callbacks for I2C-expander --- */

static void i2c_gpio_set_value(const struct gpio_pin_binding *binding, bool value)
{
	const struct i2c_expander_cfg *gpio_i2c = &binding->conn.i2c_expander;
	i2c_expander_pin_set(gpio_i2c->dev, gpio_i2c->pin, value);
}

static bool i2c_gpio_get_value(const struct gpio_pin_binding *binding)
{
	const struct i2c_expander_cfg *gpio_i2c = &binding->conn.i2c_expander;
	return i2c_expander_pin_get(gpio_i2c->dev, gpio_i2c->pin);
}

static void i2c_gpio_set_direction(const struct gpio_pin_binding *binding, uint8_t dir)
{
	const struct i2c_expander_cfg *gpio_i2c = &binding->conn.i2c_expander;
	i2c_expander_pin_set_direction(gpio_i2c->dev, gpio_i2c->pin, dir);
}

/* --- Operations table --- */

static const struct gpio_ops gpio_ops[] = {
	[GPIO_PHY_TYPE_CPU_GPIO] = {
		.set_value = cpu_gpio_set_value,
		.get_value = cpu_gpio_get_value,
		.set_direction = cpu_gpio_set_direction,
	},
	[GPIO_PHY_TYPE_I2C_GPIO_EXPANDER] = {
		.set_value = i2c_gpio_set_value,
		.get_value = i2c_gpio_get_value,
		.set_direction = i2c_gpio_set_direction,
	},
	[GPIO_PHY_TYPE_MFBSP] = {
		.set_value = mfbsp_gpio_set_value,
		.get_value = mfbsp_gpio_get_value,
		.set_direction = mfbsp_gpio_set_direction,
	}
};

static const struct gpio_ops *gpio_ops_for(const struct gpio_pin_binding *b)
{
	if (b->type == GPIO_PHY_TYPE_UNUSED)
		return NULL;

	if (b->type >= ARRAY_LENGTH(gpio_ops))
		return NULL;

	const struct gpio_ops *ops = &gpio_ops[b->type];
	if (!ops->set_value || !ops->get_value || !ops->set_direction)
		return NULL;

	return ops;
}

void rpi_gpio_set_value(const struct gpio_pin_binding *bindings, enum rpi_gpio pin, bool value)
{
	const struct gpio_pin_binding *bind = &bindings[pin];
	const struct gpio_ops *ops = gpio_ops_for(bind);

	if (!ops)
		return;

	ops->set_value(bind, value);
}

bool rpi_gpio_get_value(const struct gpio_pin_binding *bindings, enum rpi_gpio pin)
{
	const struct gpio_pin_binding *bind = &bindings[pin];
	const struct gpio_ops *ops = gpio_ops_for(bind);

	if (!ops)
		return false;

	return ops->get_value(bind);
}

void rpi_gpio_set_direction(const struct gpio_pin_binding *bindings, enum rpi_gpio pin, uint8_t dir)
{
	const struct gpio_pin_binding *bind = &bindings[pin];
	const struct gpio_ops *ops = gpio_ops_for(bind);

	if (!ops)
		return;

	ops->set_direction(bind, dir);
}

/*
 * Put every RPi GPIO pin that is bound to a CPU GPIO back into GPIO
 * function mode.
 *
 * Only CPU GPIO bindings are touched: I2C expanders and MFBSP pin
 * have no pinmux register to reprogram here. Bindings with an unset
 * base address are skipped as unused.
 *
 * Typically called after peripheral init (UART/I2C/...) to make sure
 * pins that must act as plain GPIO are not left muxed to a peripheral.
 */
void rpi_gpio_configure_function(const struct gpio_pin_binding *bindings)
{
	for (int i = 0; i < RPI_GPIO_TOTAL; i++) {
		const struct cpu_gpio_cfg *cpu_gpio = &bindings[i].conn.cpu_gpio;

		if (bindings[i].type != GPIO_PHY_TYPE_CPU_GPIO || cpu_gpio->base == 0)
			continue;
		gpio_set_function(cpu_gpio->base, cpu_gpio->bank, cpu_gpio->pin, GPIO_FUNC_GPIO);
	}
}
