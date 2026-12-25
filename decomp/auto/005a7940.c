#include "../decomp.h"

GAME_FN(0x5a7940, CDECLCALL, uint32_t, Standby_JigenBakudan, (uint32_t p)) {
    while ((GAME_VAR(uint32_t, Duel_ListState) & 0x7f00) <= 0x400) {
        uint32_t idx = (GAME_VAR(uint32_t, Duel_ListState) >> 8) & 0x7f;
        uint32_t base = Place_Card + idx * 0x90 + (p & 1) * 0xd44;
        uint32_t v = GAME_VAR(uint32_t, base) & 0xfff;
        uint32_t r = CALL(Place_HasActive, p, idx, 0x2db);
        if (r != 0) {
            uint32_t e = GAME_VAR(uint32_t, base);
            uint32_t a1 = (((idx & 0x1f) | (p << 15) | 0x20) << 16) | (v & 0xffff);
            uint32_t a2 = ((e >> 12) & 1) + ((e >> 24) & 0x7f) * 2;
            CALL(Effect_Queue, a1, a2, 0);
            {
                uint32_t s = GAME_VAR(uint32_t, Duel_ListState);
                uint32_t d = ((((s & 0xff00) + 0x100) ^ s) & 0x7f00);
                GAME_VAR(uint16_t, Duel_ListState) ^= (uint16_t)d;
            }
            return 0;
        }
        {
            uint32_t s = GAME_VAR(uint32_t, Duel_ListState);
            uint32_t d = ((((s & 0xff00) + 0x100) ^ s) & 0x7f00);
            GAME_VAR(uint16_t, Duel_ListState) ^= (uint16_t)d;
        }
    }
    return 1;
}
