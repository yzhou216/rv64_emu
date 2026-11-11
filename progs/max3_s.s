# SPDX-FileCopyrightText: 2024 Yiyu Zhou <yiyu@yiyuzhou.io>
#
# SPDX-License-Identifier: GPL-3.0-or-later

.align 4
.global max3_s

# Return the max of a0 and a1
max2_s:
	bge a0, a1, done        # if taken, a0 is already the max
	mv a0, a1               # not taken so a1 is the max
done:
	ret

/* max3_s returns max of
    a0 = a
    a1 = b
    a2 = c
*/

max3_s:
	addi sp, sp, -8         # prologue
	sd ra, (sp)

	jal max2_s
	mv a1, a0               # a1 = max2(a0, a1)
	mv a0, a2               # set up c in a0
	jal max2_s              # a0 = max2(c, max2(a, b))

	ld ra, (sp)             # epilogue
	addi sp, sp, 8
	ret
