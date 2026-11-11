/*
 * SPDX-FileCopyrightText: 2026 Yiyu Zhou <yiyu@yiyuzhou.io>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

/* Lookups in the direct-mapped and the set-associative cache */

#ifndef LOOKUP_H
#define LOOKUP_H

#include <stdint.h>

#include "cache.h"

/*
 * Where an address falls in the cache: the tag that identifies its block,
 * the index of the slot or the set that holds the block, and the offset
 * of the word within the block.
 */
struct cache_addr {
	uint64_t tag;
	uint64_t index;
	uint64_t offset;
};

/* Helpers of both lookups, in cache.c */
[[nodiscard]] struct cache_addr cache_split(const struct cache *cache,
					    uint64_t addr);
uint32_t cache_fill_block(struct cache *cache, struct cache_slot *slot,
			  uint64_t addr, uint64_t offset);

/* Lookups by the type of the cache, in dm.c and sa.c */
[[nodiscard]] uint32_t cache_lookup_dm(struct cache *cache, uint64_t addr);
[[nodiscard]] uint32_t cache_lookup_sa(struct cache *cache, uint64_t addr);

#endif /* LOOKUP_H */
