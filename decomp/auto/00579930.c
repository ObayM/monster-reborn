#include "../decomp.h"

/* if bit `bit` of the per-side flags word differs from `val`, update it and send a 0xd (or 0x800d) message */
GAME_FN(0x579930, CDECLCALL, void, Player_SetFlagBit_579930, (uint32_t side, uint32_t bit, uint32_t val)) {
    uint32_t flags = *(uint32_t *)(0xa56430 + (side & 1) * 0xd44);
    if (((flags >> (bit & 31)) & 1) != val) {
        CALL(Player_SetFlagBit_5706b0, side, bit, val);
        CALL(Event_Post_5b9170, ((side != 0) ? 0x8000u : 0u) | 0xd, bit, val, 0);
    }
}
