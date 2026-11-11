# SPDX-FileCopyrightText: 2024 Yiyu Zhou <yiyu@yiyuzhou.io>
#
# SPDX-License-Identifier: GPL-3.0-or-later

CFLAGS = -std=c2y -g -Wall -Wextra
ASFLAGS = -g -march=rv64g
LDFLAGS =

PROG = rv64_emu

# The C sources come from every directory under src
OBJS = $(patsubst %.c,%.o,$(wildcard src/*.c src/*/*.c))       \
       progs/fib_rec_c.o progs/fib_rec_s.o                     \
       progs/find_max_index_c.o progs/find_max_index_s.o       \
       progs/get_bitseq_c.o progs/get_bitseq_s.o               \
       progs/is_pal_rec_c.o progs/is_pal_rec_s.o               \
       progs/max3_c.o progs/max3_s.o                           \
       progs/str_to_int_c.o progs/str_to_int_s.o               \
       progs/int_to_str_c.o progs/int_to_str_s.o               \
       progs/midpoint_c.o progs/midpoint_s.o                   \
       progs/quadratic_c.o progs/quadratic_s.o                 \
       progs/sort_c.o progs/sort_s.o                           \
       progs/to_upper_c.o progs/to_upper_s.o

# The compiler lists the headers of each object in a .d file next to it
%.o: %.c
	$(CC) $(CFLAGS) -MMD -MP -Isrc -Iprogs -c -o $@ $<

%.o: %.s
	$(AS) $(ASFLAGS) -o $@ $<

$(PROG): $(OBJS)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^

clean:
	rm -f $(PROG) $(OBJS) $(OBJS:.o=.d)

.PHONY: clean

-include $(OBJS:.o=.d)
