#include "cache_project.h"

void process_grid_optimized_simulated(Tile *grid,
                                      int rows,
                                      int columns,
                                      Cache *cache) {
    /* TODO */
    for (int column = 0; column < columns; column++) {
        for (int row = 0; row < rows; row++) {
            Tile *tile = &grid[row * columns + column];
            int sum = 0;

            for (int lane = 0; lane < TILE_LANES; lane++) {
                long value_address = value_byte_offset(row, column, lane, columns);
                long delta_address = delta_byte_offset(row, column, lane, columns);

                cache_access(cache, (int)delta_address, 0);
                short delta = tile->deltas[lane];

                cache_access(cache, (int)value_address, 0);
                short value = tile->values[lane] + delta;

                cache_access(cache, (int)value_address, 1);
                tile->values[lane] = value;
                sum += value;
            }

            cache_access(cache, (int)checksum_byte_offset(row, column, columns), 1);
            tile->checksum = sum;
            cache_access(cache, (int)dirty_byte_offset(row, column, columns), 1);
            tile->dirty = 1;
        }
    }
}

CacheChoice choose_cache_configuration(void) {
    CacheChoice choice;

    /* TODO: choose one supported replacement, write, and allocation policy. */
    choice.replacement_policy = REPLACEMENT_FIFO;
    choice.write_policy = WRITE_BACK;
    choice.allocation_policy = WRITE_ALLOCATE;
    return choice;
}
