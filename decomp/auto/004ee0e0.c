#include "../decomp.h"

/* Adds signed delta bytes from a 512-entry table at 0x60ef03 to bytes 0-2 of an RGBA-like 4-byte value. */
GAME_FN(0x4ee0e0, THISCALL, uint32_t, Pixel32_MixSourceAlpha, (uint8_t *pixel, uint8_t *source)) {
    volatile uint8_t *out = pixel;
    const volatile uint8_t *in = source;

    uint32_t source_byte = in[2];
    uint32_t alpha = in[3];
    uint8_t dest_byte = out[2];
    uint32_t table_row = alpha << 9;
    uint32_t table_index = source_byte - (uint32_t)dest_byte;
    uint8_t delta = *(volatile uint8_t *)(ADDR(Pixel_DiffTable) + table_row + table_index);
    uint8_t mixed = delta + dest_byte;

    dest_byte = out[1];
    out[2] = mixed;

    source_byte = in[1];
    table_index = source_byte - (uint32_t)dest_byte;
    delta = *(volatile uint8_t *)(ADDR(Pixel_DiffTable) + table_row + table_index);
    mixed = delta + dest_byte;

    dest_byte = out[0];
    out[1] = mixed;

    source_byte = in[0];
    table_index = source_byte - (uint32_t)dest_byte;
    delta = *(volatile uint8_t *)(ADDR(Pixel_DiffTable) + table_row + table_index);
    mixed = delta + dest_byte;

    out[3] = 0;
    out[0] = mixed;

    return (uint32_t)(uintptr_t)pixel;
}
