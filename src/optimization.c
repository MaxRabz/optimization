#include "cache_project.h"

long process_grid_locality(Tile grid[][GRID_COLS], int rows) {
    /* TODO */
    long total = 0;
    for (int row = 0; row < rows; row++) {
        for (int column = 0; column < GRID_COLS; column++) {
            int sum = 0;
            for (int lane = 0; lane < TILE_LANES; lane++) {
                grid[row][column].values[lane] =
                    (short)(grid[row][column].values[lane] +
                            grid[row][column].deltas[lane]);
                sum += grid[row][column].values[lane];
            }
            grid[row][column].checksum = sum;
            grid[row][column].dirty = 1;
            total += sum;
        }
    }
    return total;
}

int sum_values_unrolled(const short values[TILE_LANES]) {
    /* TODO */
    (void)values;
    return 0;
}

void add_values_simd(short values[TILE_LANES],
                     const short deltas[TILE_LANES]) {
    /* TODO */
    (void)values;
    (void)deltas;
}

long process_grid_optimized(Tile grid[][GRID_COLS], int rows) {
    /* TODO */
    (void)grid;
    (void)rows;
    return 0;
}
