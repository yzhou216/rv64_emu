/*
 * SPDX-FileCopyrightText: 2024 Yiyu Zhou <yiyu@yiyuzhou.io>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <stdio.h>

#include "cache.h"

void cache_print(const struct cache *cache, const char *name)
{
	const struct cache_stats *stats = &cache->stats;
	int slots = cache->size / cache->block_size;
	uint64_t misses = stats->cold + stats->hot;
	int used = 0;

	for (int i = 0; i < slots; i++) {
		if (cache->slots[i].valid)
			used++;
	}

	printf("=== Cache %s\n", name);
	printf("Type          = ");
	if (cache->type == CACHE_DM)
		printf("direct mapped\n");
	else if (cache->type == CACHE_SA)
		printf("set associative\n");

	printf("Size          = %d words\n", cache->size);
	printf("Block size    = %d words\n", cache->block_size);
	printf("Ways          = %d\n", cache->ways);
	printf("References    = %w64u\n", stats->refs);
	printf("Hits          = %w64u (%.2f%% hit ratio)\n", stats->hits,
	       ((double)stats->hits / (double)stats->refs) * 100.00);
	printf("Misses        = %w64u (%.2f%% miss ratio)\n", misses,
	       ((double)misses / (double)stats->refs) * 100.00);
	printf("Misses (cold) = %w64u\n", stats->cold);
	printf("Misses (hot)  = %w64u\n", stats->hot);
	/* The value lines up with the others because %% prints one character */
	printf("%% Used        = %.2f%%\n", (double)used / (double)slots * 100.0);
}
