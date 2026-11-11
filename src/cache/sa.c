/*
 * SPDX-FileCopyrightText: 2024 Yiyu Zhou <yiyu@yiyuzhou.io>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "log.h"
#include "lookup.h"

/* Return the slot of a set that holds tag, or nullptr if none does */
static struct cache_slot *cache_find_tag(struct cache_slot *set, int ways,
					 uint64_t tag)
{
	for (int way = 0; way < ways; way++) {
		if (set[way].valid && set[way].tag == tag)
			return &set[way];
	}
	return nullptr;
}

/* Return the last invalid slot of a set, or nullptr if the set is full */
static struct cache_slot *cache_find_invalid(struct cache_slot *set, int ways)
{
	struct cache_slot *invalid = nullptr;

	for (int way = 0; way < ways; way++) {
		if (!set[way].valid)
			invalid = &set[way];
	}
	return invalid;
}

/* Return the least recently used slot of a set */
static struct cache_slot *cache_find_lru(struct cache_slot *set, int ways)
{
	struct cache_slot *lru = &set[0];

	for (int way = 1; way < ways; way++) {
		if (set[way].timestamp < lru->timestamp)
			lru = &set[way];
	}
	return lru;
}

/* Set-associative lookup with least recently used replacement */
uint32_t cache_lookup_sa(struct cache *cache, uint64_t addr)
{
	auto pos = cache_split(cache, addr);
	struct cache_slot *set = &cache->slots[pos.index * cache->ways];

	cache->stats.refs += 1;
	if (struct cache_slot *hit = cache_find_tag(set, cache->ways,
						    pos.tag)) {
		verbose("  cache tag hit for set %w64u way %td tag %w64X addr %w64X\n",
			pos.index, hit - set, pos.tag, addr);
		cache->stats.hits += 1;
		hit->timestamp = cache->stats.refs;
		return hit->block[pos.offset];
	}

	struct cache_slot *victim = cache_find_invalid(set, cache->ways);
	if (victim) {
		cache->stats.cold += 1;
		verbose("  cache tag (%w64X) miss for set %w64u tag %w64X addr %w64X (fill invalid slot)\n",
			victim->tag, pos.index, pos.tag, addr);
	} else {
		victim = cache_find_lru(set, cache->ways);
		cache->stats.hot += 1;
		verbose("  cache tag (%w64X) miss for set %w64u tag %w64X addr %w64X (evict address %w64X)\n",
			victim->tag, pos.index, pos.tag, addr,
			victim->tag << (cache->index_bits +
					cache->block_bits + 2) |
			pos.index << (cache->block_bits + 2));
	}

	uint32_t value = cache_fill_block(cache, victim, addr, pos.offset);
	victim->tag = pos.tag;
	victim->valid = true;
	victim->timestamp = cache->stats.refs;
	return value;
}
