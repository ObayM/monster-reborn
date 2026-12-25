#include "../decomp.h"

/* One more win for a player, at most 0x7ff. */
GAME_FN(0x5bed30, CDECLCALL, void, Record_AddWin, (int32_t player)) {
    uint32_t *entry = &((uint32_t *)ADDR(Record_Results))[player];
    uint32_t value = *entry;
    if ((value & 0x7ff) < 0x7ff)
        *entry = (((value + 1) ^ value) & 0x7ff) ^ value;
}
