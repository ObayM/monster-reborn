#include "../decomp.h"

/* Looks up bit 0x40 in a 36-byte-stride table entry selected by param. */
GAME_FN(0x5cd72b, CDECLCALL, uint32_t, sub_5cd72b, (uint32_t param)) {
    if (param >= GAME_VAR(uint32_t, 0xa586c0))
        return 0;

    uint32_t slot = (uint32_t)((int32_t)param >> 5);
    uint32_t *table = &GAME_VAR(uint32_t, 0xa585c0);
    uint8_t *entry = (uint8_t *)(uintptr_t)table[slot];
    uint32_t offset = 4 + (param & 0x1f) * 0x24;

    return (uint32_t)(entry[offset] & 0x40);
}
