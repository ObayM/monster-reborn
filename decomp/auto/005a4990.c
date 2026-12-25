#include "../decomp.h"

GAME_FN(0x5a4990, CDECLCALL, uint32_t, EndPhase_Tempest, (int32_t param)) {
    uint32_t v = GAME_VAR(uint32_t, Duel_ListState);
    if ((v & 0x7f00) > 0x400) {
        return 1;
    }
    uint32_t side = 1 - (uint32_t)param;
    uint32_t base = (side & 1) * 0xd44;
    for (;;) {
        uint32_t idx = (v >> 8) & 0x7f;
        uint32_t off = idx * 0x90 + base;
        uint32_t lo = GAME_VAR(uint32_t, Place_Card + off) & 0xfff;
        uint32_t r = CALL(Place_HasActive, side, idx, 0x5ef);
        if (r != 0) {
            uint32_t w = GAME_VAR(uint32_t, Place_Card + off);
            uint32_t a = (((idx & 0x1f) | (side << 15) | 0x820) << 16) | (lo & 0xffff);
            uint32_t b = ((w >> 12) & 1) + ((w >> 24) & 0x7f) * 2;
            CALL(Effect_Queue, a, b, 0);
            uint32_t c = GAME_VAR(uint32_t, Duel_ListState);
            uint32_t d = (((c & 0xff00) + 0x100) ^ c) & 0x7f00;
            GAME_VAR(uint16_t, Duel_ListState) ^= (uint16_t)d;
            return 0;
        }
        uint32_t c = GAME_VAR(uint32_t, Duel_ListState);
        uint32_t d = (((c & 0xff00) + 0x100) ^ c) & 0x7f00;
        GAME_VAR(uint16_t, Duel_ListState) ^= (uint16_t)d;
        v = GAME_VAR(uint32_t, Duel_ListState);
        if ((v & 0x7f00) > 0x400) {
            return 1;
        }
    }
}
