#include "cache_project.h"

void cache_init(Cache *cache,
                int capacity,
                int replacement_policy,
                int write_policy,
                int allocation_policy) {
    /* TODO */
    cache->capacity = capacity;
    cache->replacement_policy = replacement_policy;
    cache->write_policy = write_policy;
    cache->allocation_policy = allocation_policy;
    cache->clock = 0;
    cache->random_state = 1;
    cache->hits = 0;
    cache->misses = 0;
    cache->evictions = 0;
    cache->write_backs = 0;
    cache->lower_level_writes = 0;

    for (int i = 0; i < MAX_CACHE_LINES; i++) {
        cache->lines[i].valid = 0;
        cache->lines[i].line_number = 0;
        cache->lines[i].dirty = 0;
        cache->lines[i].inserted_at = 0;
        cache->lines[i].last_used_at = 0;
    }
}

int cache_find_line(const Cache *cache, int line_number) {
    /* TODO */
    for (int i = 0; i < cache->capacity; i++) {
        if (cache->lines[i].valid && cache->lines[i].line_number == line_number) return i;
    }
    return -1;
}

int choose_fifo(const Cache *cache) {
    /* TODO */
    int time = cache->lines[0].inserted_at;
    int returnIndex = 0;
    for (int i = 1; i < cache->capacity; i++) {
        if (cache->lines[i].inserted_at < time) {
            time = cache->lines[i].inserted_at;
            returnIndex = i;
        }
    }
    return returnIndex;
}

int choose_lru(const Cache *cache) {
    /* TODO */
    int time = cache->lines[0].last_used_at;
    int returnIndex = 0;
    for (int i = 1; i < cache->capacity; i++) {
        if (cache->lines[i].last_used_at < time) {
            time = cache->lines[i].last_used_at;
            returnIndex = i;
        }
    }
    return returnIndex;
}

int choose_random(Cache *cache) {
    /* TODO */
    return supplied_random_slot(cache);
}

void cache_access(Cache *cache, int byte_address, int is_write) {
    /* TODO */
    int line_number = byte_address / CACHE_LINE_BYTES;
    int slot = cache_find_line(cache, line_number);

    if (slot != -1) {
        cache->hits++;
        if (is_write == 1) {
            if (cache->write_policy == 0) {
                cache->lower_level_writes++;
            } else {
                cache->lines[slot].dirty = 1;
            }
        }
        cache->lines[slot].last_used_at = cache->clock;
    } else {
        cache->misses++;
        if (is_write == 1 && cache->allocation_policy == 1) {
            cache->lower_level_writes++;
        } else {
            slot = -1;

            for (int i = 0; i < cache->capacity; i++) {
                if (!cache->lines[i].valid) {
                    slot = i;
                    break;
                }
            }

            if (slot == -1) {
                if (cache->replacement_policy == 0) slot = choose_fifo(cache);
                else if (cache->replacement_policy == 1) slot = choose_lru(cache);
                else slot = choose_random(cache);

                if (cache->lines[slot].dirty) {
                    cache->write_backs++;
                    cache->lower_level_writes++;
                }
                cache->evictions++;
            }

            cache->lines[slot].valid = 1;
            cache->lines[slot].line_number = line_number;
            cache->lines[slot].dirty = 0;
            cache->lines[slot].inserted_at = cache->clock;
            cache->lines[slot].last_used_at = cache->clock;

            if (is_write == 1) {
                if (cache->write_policy == 0) cache->lower_level_writes++;
                else cache->lines[slot].dirty = 1;
            }
        }
    }
    cache->clock++;
}

void cache_flush(Cache *cache) {
    /* TODO */
    for (int i = 0; i < cache->capacity; i++) {
        if (cache->lines[i].dirty) {
            cache->write_backs++;
            cache->lower_level_writes++;
            cache->lines[i].dirty = 0;
        }
    }
}
