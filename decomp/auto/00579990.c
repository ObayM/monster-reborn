#include "../decomp.h"

GAME_FN(0x579990, CDECLCALL, void, Place_ChangeFlag,
        (uint32_t side, int32_t slot, uint32_t bit, int32_t set))
{
    uint32_t cur = *(uint32_t *)(ADDR(Place_State) + slot * 144 + (side & 1) * 3396);
    cur = (cur >> (bit & 31)) & 1;
    if ((int32_t)cur != set) {
        CALL(Place_SetFlag, side, slot, bit, set);
        CALL(Event_Post, (side != 0) ? 0x800e : 0xe, slot, bit, set);
    }
}
