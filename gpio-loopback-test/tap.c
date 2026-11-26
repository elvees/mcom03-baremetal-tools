// SPDX-License-Identifier: MIT
// Copyright 2026 RnD Center "ELVEES", JSC

#include "tap.h"
#include <stdbool.h>
#include <stdarg.h>
#include <stddef.h>
#include <uart.h>

static int total_count = 0;
static int current_id = 0;

static bool is_string_empty(const char *str)
{
	return str == NULL || *str == '\0';
}

static void emit(bool ok, const char *directive, const char *reason, char *fmt, va_list ap)
{
	uart_printf(UART0, "%s %d", (ok ? "ok" : "not ok"), current_id);

	if (!is_string_empty(fmt)) {
		uart_printf(UART0, " - ");
		uart_vprintf(UART0, fmt, ap);
	}

	if (!is_string_empty(directive)) {
		uart_printf(UART0, " %s", directive);
		if (!is_string_empty(reason))
			uart_printf(UART0, " %s", reason);
	}

	uart_printf(UART0, "\n");
}

void tap_ok(bool condition, char *fmt, ...)
{
	va_list ap;
	va_start(ap, fmt);
	emit(condition, NULL, NULL, fmt, ap);
	va_end(ap);
}

void tap_todo(bool condition, const char *reason, char *fmt, ...)
{
	va_list ap;
	va_start(ap, fmt);
	emit(condition, "# TODO", reason, fmt, ap);
	va_end(ap);
}

void tap_skip(char *fmt, ...)
{
	va_list ap;
	va_start(ap, fmt);
	emit(true, "# SKIP", NULL, fmt, ap);
	va_end(ap);
}

void tap_run(const struct tap_case *cases, const uint32_t cases_count)
{
	total_count = 0;
	for (uint32_t i = 0; i < cases_count; i++)
		total_count += cases[i].args_count;

	uart_printf(UART0, "TAP version 13\n");
	uart_printf(UART0, "1..%d\n", total_count);

	for (uint32_t i = 0; i < cases_count; i++) {
		const struct tap_case *c = &cases[i];
		for (uint32_t j = 0; j < c->args_count; j++) {
			current_id++;
			c->tap_test_fn((const char *)c->args + j * c->arg_size);
		}
	}
	uart_printf(UART0, "# TAP_END\n");
}
