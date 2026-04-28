#include "cache-sim.h"

#include "memalloc.h"

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>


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
  //TODO
  CacheSim *cache = NULL;
  return cache;
}

/** Free all resources used by cache-simulation structure *cache */
void
free_cache_sim(CacheSim *cache)
{
  //TODO
}

/************************* Simulation Routine **************************/


//TODO: add auxiliary function definitions as needed


/** Return result for reading (is_write == false) or writing (is_write == true)
 *  access_addr from cache
 */
CacheResult
cache_sim_result(CacheSim *cache, MemAddr access_addr, bool is_write)
{
  //TODO
  CacheResult result = { 0 };
  return result;
}
