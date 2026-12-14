#include "cache_project.h"

int tile_size_bytes(void) {
    /* TODO */
    return 60;
}

int tile_type_offset(void) {
    /* TODO */
    return 0;
}

int tile_values_offset(void) {
    /* TODO */
    return 2;
}

int tile_deltas_offset(void) {
    /* TODO */
    return 26;
}

int tile_checksum_offset(void) {
    /* TODO */
    return 52;
}

int tile_dirty_offset(void) {
    /* TODO */
    return 56;
}

long tile_byte_offset(int row, int column, int columns) {
    /* TODO */
    int result = columns * row;
    result += column;
    result *= tile_size_bytes(); 
    return result;
}

long value_byte_offset(int row, int column, int lane, int columns) {
    /* TODO */
    int result = tile_byte_offset(row, column, columns);
    result += (tile_values_offset() + (2*lane));
    return result;
}

long delta_byte_offset(int row, int column, int lane, int columns) {
    /* TODO */
    int result = tile_byte_offset(row, column, columns);
    result += (tile_deltas_offset() + (2*lane));
    return result;
}

long checksum_byte_offset(int row, int column, int columns) {
    /* TODO */
    int result = tile_byte_offset(row, column, columns);
    return result + tile_checksum_offset();
}

long dirty_byte_offset(int row, int column, int columns) {
    /* TODO */
    int result = tile_byte_offset(row, column, columns);
    return result + tile_dirty_offset();
}
