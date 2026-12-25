#include "../decomp.h"

/* One more loss for a player, at most 0x7ff. */
GAME_FN(0x5bed60, CDECLCALL, void, Record_AddLoss, (uint32_t index)) {
    uint32_t *entry = (uint32_t *)((uintptr_t)&Record_Results + index * 4);
    uint32_t value = *entry;
    if ((value & 0x3ff800) < 0x3ff800)
        *entry = ((((value & 0xfffff800) + 0x800) ^ value) & 0x3ff800) ^ value;
}
