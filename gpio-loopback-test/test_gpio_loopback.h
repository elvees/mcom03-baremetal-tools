// SPDX-License-Identifier: MIT
// Copyright 2026 RnD Center "ELVEES", JSC

#ifndef TEST_GPIO_LOOPBACK_H
#define TEST_GPIO_LOOPBACK_H

#include <stdbool.h>

#include "rpi_gpio.h"
#include "tap.h"

struct test_rpi_gpio_loopback_arg {
	enum rpi_gpio out;
	enum rpi_gpio in;
	bool result;
	const char *todo;
};

void test_rpi_gpio_loopback(const void *arg);

#endif
