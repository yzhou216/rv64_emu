/*
 * SPDX-FileCopyrightText: 2026 Yiyu Zhou <yiyu@yiyuzhou.io>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <errno.h>
#include <limits.h>
#include <stdlib.h>

#include "parse.h"

bool parse_int(const char *arg, int *value)
{
	char *end;

	errno = 0;
	long n = strtol(arg, &end, 10);
	if (end == arg || *end || errno || n < INT_MIN || n > INT_MAX)
		return false;
	*value = n;
	return true;
}
