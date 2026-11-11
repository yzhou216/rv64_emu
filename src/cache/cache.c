/*
 * SPDX-FileCopyrightText: 2024 Yiyu Zhou <yiyu@yiyuzhou.io>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <stdbit.h>
#include <stdcountof.h>

#include "log.h"
#include "lookup.h"

/*
 * Return whether the simulator can model the cache: size words in blocks
 * of block_size words, grouped into sets of ways slots.  The masks in
 * cache_init() need a power of two for both the block size and the number
 * of sets, and all slots have to fit.
 */
bool cache_valid(const struct cache *cache)
{
	if (cache->block_size < 1 || cache->block_size > CACHE_MAX_BLOCK_SIZE ||
	    !stdc_has_single_bit((unsigned int)cache->block_size) ||
	    cache->ways < 1 || cache->size < 1 ||
	    cache->size % cache->block_size)
		return false;

	int slots = cache->size / cache->block_size;
	if (slots > (int)countof(cache->slots) || slots % cache->ways)
		return false;
	return stdc_has_single_bit((unsigned int)(slots / cache->ways));
}

void cache_init(struct cache *cache)
{
	if (cache->type == CACHE_NONE)
		return;

	cache->block_mask = cache->block_size - 1;
	cache->index_mask = cache->size / cache->block_size / cache->ways - 1;

	cache->index_bits = stdc_trailing_ones(cache->index_mask);
	cache->block_bits = stdc_trailing_ones(cache->block_mask);

	for (size_t i = 0; i < countof(cache->slots); i++)
		cache->slots[i] = (struct cache_slot){};

	cache->stats = (struct cache_stats){};

	verbose("Cache initialized.\n");
}

struct cache_addr cache_split(const struct cache *cache, uint64_t addr)
{
	uint64_t word = addr >> 2;

	return (struct cache_addr){
		.tag = word >> (cache->block_bits + cache->index_bits),
		.index = (word >> cache->block_bits) & cache->index_mask,
		.offset = word & cache->block_mask,
	};
}

/*
 * Replace the contents of a slot with the block of memory that holds the
 * word at addr, which is word offset of the block, and return that word.
 */
uint32_t cache_fill_block(struct cache *cache, struct cache_slot *slot,
			  uint64_t addr, uint64_t offset)
{
	const uint32_t *block = (const uint32_t *)addr - offset;

	for (int i = 0; i < cache->block_size; i++)
		slot->block[i] = block[i];
	return slot->block[offset];
}

/* Fetch the instruction word at addr through the simulated cache, if any */
uint32_t cache_lookup(struct cache *cache, uint64_t addr)
{
	switch (cache->type) {
	case CACHE_DM:
		return cache_lookup_dm(cache, addr);
	case CACHE_SA:
		return cache_lookup_sa(cache, addr);
	case CACHE_NONE:
		break;
	}
	return *(const uint32_t *)addr;
}
