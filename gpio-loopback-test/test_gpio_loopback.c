// SPDX-License-Identifier: MIT
// Copyright 2026 RnD Center "ELVEES", JSC

#include "test_gpio_loopback.h"

#include <gpio.h>
#include <delay.h>

#include "tap.h"

void test_rpi_gpio_loopback(const void *arg)
{
	const struct test_rpi_gpio_loopback_arg *a = (const struct test_rpi_gpio_loopback_arg *)arg;
	const struct gpio_pin_binding *bindings = rpi_gpio_get_bindings();

	char *fmt_desc = "loopback RPI_GPIO%d -> RPI_GPIO%d";
	enum rpi_gpio pin_in = a->in;
	enum rpi_gpio pin_out = a->out;
	bool expected = a->result;
	bool check;

	if (pin_in == pin_out) {
		check = false;
		goto assert_check;
	}

	rpi_gpio_set_direction(bindings, pin_out, GPIO_DIR_OUT);
	rpi_gpio_set_direction(bindings, pin_in, GPIO_DIR_IN);

	bool ok = true;
	for (int lvl = 0; lvl < 2; lvl++) {
		rpi_gpio_set_value(bindings, pin_out, lvl);
		udelay(10);
		uint8_t got = rpi_gpio_get_value(bindings, pin_in);
		if (got != lvl) {
			ok = false;
			break;
		}
	}

	check = (ok == expected);

assert_check:
	if (a->todo)
		tap_todo(check, a->todo, fmt_desc, pin_out, pin_in);
	else
		tap_ok(check, fmt_desc, pin_out, pin_in);
}
