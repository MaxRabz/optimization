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
    int sum = 0;
    for (int i = 0; i < 12; i += 4) {
        sum += values[i];
        sum += values[i+1];
        sum += values[i+2];
        sum += values[i+3];
    }
    return sum;
}

void add_values_simd(short values[TILE_LANES],
                     const short deltas[TILE_LANES]) {
    /* TODO */
    __m128i vec_a = _mm_loadu_si128((const __m128i*)&values[0]);
    __m128i vec_b = _mm_loadu_si128((const __m128i*)&deltas[0]);
    __m128i vec_out = _mm_add_epi16(vec_a, vec_b);
    _mm_storeu_si128((__m128i*)&values[0], vec_out);
    for (int i = 8; i < 12; i++) {
        values[i] += deltas[i];
    }
}

long process_grid_optimized(Tile grid[][GRID_COLS], int rows) {
    /* TODO */
    long total = 0;
    for (int row = 0; row < rows; row++) {
        for (int column = 0; column < GRID_COLS; column++) {
            add_values_simd(grid[row][column].values, grid[row][column].deltas);
            grid[row][column].checksum = sum_values_unrolled(grid[row][column].values);
            grid[row][column].dirty = 1;
            total += grid[row][column].checksum;
        }
    }
    return total;
}
