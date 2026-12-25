#include "../decomp.h"

/* rolls a per-slot RNG value and requests an entry of kind 0xb, storing a non-null result as pending data */
GAME_FN(0x40af10, CDECLCALL, void, Command_PickRandomHandCard, (void)) {
    uint32_t idx = ((Event_Current & 0xffff) >> 15) & 1;
    uint16_t word = *(uint16_t *)(ADDR(Player_HandCount) + idx * 0xd44); /* 849 * 4 */
    uint32_t low = word & 0xff;

    if (low < 2) {
        Command_State &= 0xffffbfff;
        return;
    }

    uint32_t v = Command_State;
    if ((v & 0x7f) > 0x20) {
        Command_State = v & 0xffffbfff;
        return;
    }

    uint32_t rem = ((v >> 1) & 0x3f) % low;
    v ^= ((v + 1) ^ v) & 0x7f;
    Command_State = v;

    uint32_t r = CALL(CardViews_Get, idx, 0xb, rem);
    if (r != 0) {
        Cursor_CardObject = r;
        CardView_HoverGlow = 1;
    }
}
