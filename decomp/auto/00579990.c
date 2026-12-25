#include "../decomp.h"

/* checks a bit flag; if it differs from the desired value, updates it and posts an event */
GAME_FN(0x579990, CDECLCALL, void, Flags_CheckAndUpdate,
        (uint32_t side, int32_t slot, uint32_t bit, int32_t set))
{
    uint32_t cur = *(uint32_t *)(0xa55e00 + slot * 144 + (side & 1) * 3396);
    cur = (cur >> (bit & 31)) & 1;
    if ((int32_t)cur != set) {
        CALL(Flags_SetBit_570710, side, slot, bit, set);
        CALL(Event_Post_5b9170, (side != 0) ? 0x800e : 0xe, slot, bit, set);
    }
}
