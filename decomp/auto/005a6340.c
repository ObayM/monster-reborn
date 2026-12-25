#include "../decomp.h"

GAME_FN(0x5a6340, CDECLCALL, uint32_t, Standby_DancingFairy, (uint32_t param_1)) {
    uint32_t v = GAME_VAR(uint32_t, Duel_ListState);
    if ((v & 0x7f00) > 0x400) {
        return 1;
    }

    uint32_t side = param_1 & 1;
    uint32_t ebp = side * 3;
    ebp = ebp * 9;
    ebp <<= 1;
    ebp -= side;
    ebp <<= 4;
    ebp += side;
    ebp <<= 2; /* == side * 0xd44 */

    for (;;) {
        uint32_t slot = (GAME_VAR(uint32_t, Duel_ListState) >> 8) & 0x7f;
        uint32_t ebx = slot * 0x90 + ebp;
        uint32_t edi = GAME_VAR(uint32_t, Place_Card + ebx) & 0xfff;

        uint32_t r = CALL(Place_HasActive, param_1, slot, 0x59e);
        if (r != 0 && (GAME_VAR(uint8_t, Place_Flags + ebx) & 1)) {
            CALL(Event_ShowEffect, param_1, edi, slot);
            CALL(Player_GainLife, param_1, 1000);

            uint32_t w = GAME_VAR(uint32_t, Duel_ListState);
            uint32_t c = (((w & 0xff00) + 0x100) ^ w) & 0x7f00;
            GAME_VAR(uint16_t, Duel_ListState) ^= (uint16_t)c;
            return 0;
        }

        uint32_t w = GAME_VAR(uint32_t, Duel_ListState);
        uint32_t c = (((w & 0xff00) + 0x100) ^ w) & 0x7f00;
        GAME_VAR(uint16_t, Duel_ListState) ^= (uint16_t)c;

        if ((GAME_VAR(uint32_t, Duel_ListState) & 0x7f00) > 0x400) {
            break;
        }
    }
    return 1;
}
