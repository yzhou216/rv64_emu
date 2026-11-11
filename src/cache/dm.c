/*
 * SPDX-FileCopyrightText: 2024 Yiyu Zhou <yiyu@yiyuzhou.io>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "log.h"
#include "lookup.h"

/* Direct-mapped lookup */
uint32_t cache_lookup_dm(struct cache *cache, uint64_t addr)
{
	auto pos = cache_split(cache, addr);
	struct cache_slot *slot = &cache->slots[pos.index];

	cache->stats.refs += 1;
	if (slot->valid && slot->tag == pos.tag) {
		cache->stats.hits += 1;
		verbose("  cache tag hit for index %w64u tag %w64X addr %w64X\n",
			pos.index, pos.tag, addr);
		return slot->block[pos.offset];
	}

	if (slot->valid) {
		cache->stats.hot += 1;
		verbose("  cache tag (%w64X) miss for index %w64u tag %w64X addr %w64X (hot)\n",
			slot->tag, pos.index, pos.tag, addr);
	} else {
		cache->stats.cold += 1;
		verbose("  cache tag (%w64X) miss for index %w64u tag %w64X addr %w64X (cold)\n",
			slot->tag, pos.index, pos.tag, addr);
	}
	slot->valid = true;
	slot->tag = pos.tag;
	return cache_fill_block(cache, slot, addr, pos.offset);
}
