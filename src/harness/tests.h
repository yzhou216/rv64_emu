/*
 * SPDX-FileCopyrightText: 2026 Yiyu Zhou <yiyu@yiyuzhou.io>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

/* Runs of the test programs, which the table in harness.c lists */

#ifndef TESTS_H
#define TESTS_H

#include "emu/rv_emu.h"

/* Most elements in an array or a string that a run passes to a program */
constexpr int MAX_ARRAY = 1024;

/* Programs that take and return numbers, in ints.c */
bool fib_rec_test(int argc, char **argv, struct rv_state *state);
bool get_bitseq_test(int argc, char **argv, struct rv_state *state);
bool max3_test(int argc, char **argv, struct rv_state *state);
bool midpoint_test(int argc, char **argv, struct rv_state *state);
bool quadratic_test(int argc, char **argv, struct rv_state *state);

/* Programs that take or return strings, in strings.c */
bool int_to_str_test(int argc, char **argv, struct rv_state *state);
bool is_pal_test(int argc, char **argv, struct rv_state *state);
bool str_to_int_test(int argc, char **argv, struct rv_state *state);
bool to_upper_test(int argc, char **argv, struct rv_state *state);

/* Programs that take or return arrays, in arrays.c */
bool insn_test(int argc, char **argv, struct rv_state *state);
bool sort_test(int argc, char **argv, struct rv_state *state);

#endif /* TESTS_H */
