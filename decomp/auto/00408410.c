#include "../decomp.h"

/* clears a mode-indexed slot, notifies a subsystem, and updates two state bitfields */
GAME_FN(0x408410, CDECLCALL, uint32_t, sub_408410, (void)) {
    uint32_t v = GAME_VAR(uint32_t, Event_Current);
    v &= 0xffffu;
    v >>= 15;
    uint32_t sel = v & 1u;
    uint32_t off = sel * 3u;
    off *= 9u;
    off <<= 1;
    off -= sel;
    off <<= 4;
    off += sel;
    void *obj = (void *)(GAME_VAR(uint32_t, 0x5f3280) + (v << 6) + 0xe68u);
    *(uint16_t *)(Player_LifePoints + off * 4u) = 0;
    uint32_t r = CALL(ClampNegAt24_47c4d0, obj, 0);
    uint32_t g = GAME_VAR(uint32_t, Command_State);
    GAME_VAR(uint16_t, Duel_Seats) |= 0x240;
    g &= ~0x4000u;
    GAME_VAR(uint32_t, Command_State) = g;
    return r;
}
