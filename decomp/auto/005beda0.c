#include "../decomp.h"

/* One more draw for a player, at most 0x3ff. Returns the wins and losses so far. */
GAME_FN(0x5beda0, CDECLCALL, uint32_t, Record_AddDraw, (uint32_t index)) {
    uint32_t *entry = &GAME_VAR(uint32_t, ADDR(Record_Results) + 4 * index);   /* Record_Results[index] */
    uint32_t value = *entry;
    uint32_t draws = value & 0xffc00000;
    if (draws == 0xffc00000)
        return value;
    uint32_t old = value & 0x3fffff;
    *entry = (draws + 0x400000) ^ old;
    return old;
}
