#include "../decomp.h"

/* rolls a per-slot RNG value and requests an entry of kind 0xb, storing a non-null result as pending data */
GAME_FN(0x40af10, CDECLCALL, void, Slot_RollEntry, (void)) {
    uint32_t idx = ((GAME_VAR(uint32_t, Event_Current) & 0xffff) >> 15) & 1;
    uint16_t word = *(uint16_t *)(Player_HandCount + idx * 0xd44); /* 849 * 4 */
    uint32_t low = word & 0xff;

    if (low < 2) {
        GAME_VAR(uint32_t, Command_State) &= 0xffffbfff;
        return;
    }

    uint32_t v = GAME_VAR(uint32_t, Command_State);
    if ((v & 0x7f) > 0x20) {
        GAME_VAR(uint32_t, Command_State) = v & 0xffffbfff;
        return;
    }

    uint32_t rem = ((v >> 1) & 0x3f) % low;
    v ^= ((v + 1) ^ v) & 0x7f;
    GAME_VAR(uint32_t, Command_State) = v;

    uint32_t r = CALL(Slot_GetEntry, idx, 0xb, rem);
    if (r != 0) {
        GAME_VAR(uint32_t, Cursor_CardObject) = r;
        GAME_VAR(uint8_t, 0x5f2fe0) = 1;
    }
}
