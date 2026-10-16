// SPDX-License-Identifier: MIT
// Copyright 2026 RnD Center "ELVEES", JSC

#ifndef BOARD_CONFIG_H
#define BOARD_CONFIG_H

#include <stddef.h>

#include "rpi_gpio.h"

/*
 * init_board - optional callback for board specific initialization.
 * cases/cases_count - pack of TAP-tests for this board.
 */

struct board_test_config {
	enum board_type board;
	void (*init_board)(void);
	const struct tap_case *cases;
	size_t cases_count;
};

/*
 * Returng test configuration for specific board.
 * NULL for cases where board_type has not configuration.
 */
const struct board_test_config *board_get_test_config(enum board_type type);

#endif
