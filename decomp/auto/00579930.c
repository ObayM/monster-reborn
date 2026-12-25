#include "../decomp.h"

GAME_FN(0x579930, CDECLCALL, void, Player_ChangeFlag, (uint32_t side, uint32_t bit, uint32_t val)) {
    uint32_t flags = *(uint32_t *)(ADDR(Player_State) + (side & 1) * 0xd44);
    if (((flags >> (bit & 31)) & 1) != val) {
        CALL(Player_SetFlag, side, bit, val);
        CALL(Event_Post, ((side != 0) ? 0x8000u : 0u) | 0xd, bit, val, 0);
    }
}
