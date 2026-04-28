#include "cache-sim.h"

#include "memalloc.h"

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>


/************************** Type Definitions  **************************/


//struct for a single cache line 
typedef struct { 
	bool is_valid; 	// true if line holds valid data 
	bool is_dirty; 	// true if line has been written to before
	MemAddr tag; 	
	unsigned long time; 
} CacheLine;

//struct for a cache set with multiple cache lines using struct CacheLine
typedef struct { 
	CacheLine *lines; 
	unsigned next_idx;
} CacheSet; 

struct CacheSimImpl {
	CacheParams params;
	CacheSet *sets;
	unsigned long clock; 

	unsigned n_sets;
	unsigned long set_mask;
	unsigned long tag_shift;
};

/******************** Creation / Destruction Routines ******************/

/** Create and return a new cache-simulation structure for a
 *  cache for main memory with the specified cache parameters params.
 *  No requirement that *params remains valid after this call.
 */
CacheSim *
new_cache_sim(const CacheParams *params)
{
	CacheSim *cache = malloc_chk(sizeof(CacheSim));
	cache->params = *params;
	cache->clock = 0;

	unsigned n_sets = 1u << params->n_set_index_bits;
	cache->n_sets = n_sets;

	cache->set_mask = (unsigned long)(n_sets - 1);

	cache->tag_shift = params->n_set_index_bits + params->n_blk_offset_bits;

	cache->sets = calloc_chk(n_sets, sizeof(CacheSet));

	unsigned E = params->n_lines_per_set;
	for(unsigned i = 0; i < n_sets; i++) {
		cache->sets[i].lines = calloc_chk(E, sizeof(CacheLine));
	}

	return cache;
}

/** Free all resources used by cache-simulation structure *cache */
void
free_cache_sim(CacheSim *cache)
{
	if (!cache) return;
	unsigned n_sets = cache->n_sets;
	for (unsigned i = 0; i < n_sets; i++) {
		free(cache->sets[i].lines);
	}
	free(cache->sets);
	free(cache);
}

/************************* Simulation Routine **************************/

static inline unsigned 
get_set_index(const CacheSim *cache, MemAddr addr)
{
	return (unsigned)((addr >> cache->params.n_blk_offset_bits) & cache->set_mask);
}

static inline MemAddr
get_tag(const CacheSim *cache, MemAddr addr)
{
	return addr >> cache->tag_shift;
}

static inline MemAddr
reconstruct_addr(const CacheSim *cache, MemAddr tag, unsigned set_idx)
{
	return (tag << cache->tag_shift) | ((MemAddr)set_idx << cache->params.n_blk_offset_bits);
}

static unsigned choose_victim(const CacheSim *cache, unsigned set_idx){
	CacheSet *set = &cache->sets[set_idx];
	unsigned E = cache->params.n_lines_per_set;
	Replacement rep = cache->params.replacement;

	if (rep == RANDOM_R) {
		return (unsigned)(rand() % (int)E);
	}

	unsigned best = 0;
	for (unsigned i = 1; i < E; i++) { 
		unsigned long t_best = set->lines[best].time;
		unsigned long t_i = set->lines[i].time;
		if(rep == LRU_R ? (t_i < t_best) : (t_i > t_best)){
			best = i;
		}
	}
	return best;
}


/** Return result for reading (is_write == false) or writing (is_write == true)
 *  access_addr from cache
 */
CacheResult
cache_sim_result(CacheSim *cache, MemAddr access_addr, bool is_write)
{
	CacheResult result = { 0 };
	result.access_addr = access_addr;

	unsigned set_idx = get_set_index(cache, access_addr);
	MemAddr tag = get_tag(cache, access_addr);
	CacheSet *set = &cache->sets[set_idx];
	unsigned E = cache->params.n_lines_per_set;

	unsigned long now = ++cache->clock;

	for (unsigned i = 0; i < E; i++) {
		CacheLine *line = &set->lines[i];
		if (line->is_valid && line->tag == tag) {
			if (is_write) line->is_dirty = true;
			line->time = now;
			result.status = CACHE_HIT;
			return result;
		}
	}

	if (set->next_idx < E) {
		unsigned slot = set->next_idx++;
		CacheLine *line = &set->lines[slot];
		line->is_valid = true;
		line->is_dirty = is_write;
		line->tag = tag;
		line->time = now;
		result.status = CACHE_MISS_WITHOUT_REPLACE;
		return result;
	}

	unsigned victim_idx = choose_victim(cache, set_idx);
	CacheLine *victim = &set->lines[victim_idx];

	result.status = CACHE_MISS_WITH_REPLACE;
	result.replace_addr = reconstruct_addr(cache, victim->tag, set_idx);
	result.is_dirty = victim->is_dirty;

	victim->tag = tag;
	victim->is_dirty = is_write;
	victim->time = now;
	
	return result;
}
