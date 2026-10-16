// SPDX-License-Identifier: MIT
// Copyright 2026 RnD Center "ELVEES", JSC

#include "board_config.h"

extern const struct board_test_config board_test_config_smarc_r3_0_0_smarccb_r3_3_0;
extern const struct board_test_config board_test_config_q7_r3_3_0_q7cb_r3_3_0;

static const struct board_test_config *registry[] = {
	&board_test_config_smarc_r3_0_0_smarccb_r3_3_0,
	&board_test_config_q7_r3_3_0_q7cb_r3_3_0,
};

const struct board_test_config *board_get_test_config(enum board_type type)
{
	for (size_t i = 0; i < ARRAY_LENGTH(registry); i++)
		if (registry[i]->board == type)
			return registry[i];
	return NULL;
}
