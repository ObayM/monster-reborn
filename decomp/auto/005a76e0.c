#include "../decomp.h"

/* advances through a cursor in DAT_00a57800 (bits 8-14), calling Place_HasActive for each slot until one succeeds, then fires Effect_Queue */
static void AdvanceCursor_5a76e0(void) {
    uint32_t w = GAME_VAR(uint32_t, Duel_ListState);
    uint16_t dx = (uint16_t)((((w & 0xff00) + 0x100) ^ w) & 0x7f00);
    GAME_VAR(uint16_t, Duel_ListState) ^= dx;
}

GAME_FN(0x5a76e0, CDECLCALL, uint32_t, Standby_Tidal, (int32_t param)) {
    uint32_t st = GAME_VAR(uint32_t, Duel_ListState);
    if ((st & 0x7f00) > 0x400)
        return 1;
    uint32_t side = 1 - (uint32_t)param;
    uint32_t base = Place_Card + (side & 1) * 3396;
    for (;;) {
        uint32_t idx = (st >> 8) & 0x7f;
        uint32_t addr = base + idx * 0x90;
        uint32_t lo = GAME_VAR(uint32_t, addr) & 0xfff;
        uint32_t r = CALL(Place_HasActive, side, idx, 0x5ed);
        if (r != 0) {
            uint32_t v = GAME_VAR(uint32_t, addr);
            uint32_t a = ((idx & 0x1f) | (side << 15)) | 0x20;
            a = (a << 16) | (lo & 0xffff);
            uint32_t b = ((v >> 12) & 1) + ((v >> 24) & 0x7f) * 2;
            CALL(Effect_Queue, a, b, 0);
            AdvanceCursor_5a76e0();
            return 0;
        }
        AdvanceCursor_5a76e0();
        st = GAME_VAR(uint32_t, Duel_ListState);
        if ((st & 0x7f00) > 0x400)
            return 1;
    }
}
