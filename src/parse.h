/*
 * SPDX-FileCopyrightText: 2026 Yiyu Zhou <yiyu@yiyuzhou.io>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

/* Numbers in the arguments of rv64_emu and of the test programs */

#ifndef PARSE_H
#define PARSE_H

/* Parse a decimal int, or return false if arg is not one */
[[nodiscard]] bool parse_int(const char *arg, int *value);

#endif /* PARSE_H */
