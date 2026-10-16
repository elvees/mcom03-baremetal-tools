// SPDX-License-Identifier: MIT
// Copyright 2026 RnD Center "ELVEES", JSC

#ifndef TAP_H
#define TAP_H

#include <stdint.h>
#include <stdbool.h>

struct tap_case {
	const char *name;
	void (*tap_test_fn)(const void *arg);
	const void *args;
	uint32_t args_count;
	uint32_t arg_size;
};

void tap_ok(bool condition, char *fmt, ...);
void tap_todo(bool condition, const char *reason, char *fmt, ...);
void tap_skip(char *fmt, ...);
void tap_run(const struct tap_case *cases, const uint32_t cases_count);

#endif
