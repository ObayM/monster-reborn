#include "../decomp.h"

GAME_FN(0x5a4860, CDECLCALL, uint32_t, EndPhase_DestinyBoard, (int32_t param)) {
    if ((GAME_VAR(uint32_t, Duel_ListState) & 0x7f00) < 0x500) {
        uint32_t side = 1 - (uint32_t)param;
        for (;;) {
            uint32_t slot = ((GAME_VAR(uint32_t, Duel_ListState) >> 8) & 0x7f) + 5;
            uint32_t idx = slot * 0x24 + (side & 1) * 0x351;
            uint32_t low = GAME_VAR(uint32_t, Place_Card + idx * 4) & 0xfff;
            if (CALL(Place_HasActive, side, slot, 0x5f8) != 0) {
                int32_t r = (int32_t)CALL(Field_FindFreeSpellZone, side);
                if (r > -1) {
                    uint32_t v = GAME_VAR(uint32_t, Place_Card + idx * 4);
                    uint32_t a1 = (((slot & 0x1f) | (side << 15) | 0x820) << 16) | (low & 0xffff);
                    uint32_t a2 = ((v >> 12) & 1) + ((v >> 24) & 0x7f) * 2;
                    CALL(Effect_Queue, a1, a2, 0);
                    uint32_t s = GAME_VAR(uint32_t, Duel_ListState);
                    GAME_VAR(uint16_t, Duel_ListState) ^= (uint16_t)((((s & 0xff00) + 0x100) ^ s) & 0x7f00);
                    return 0;
                }
            }
            {
                uint32_t s = GAME_VAR(uint32_t, Duel_ListState);
                GAME_VAR(uint16_t, Duel_ListState) ^= (uint16_t)((((s & 0xff00) + 0x100) ^ s) & 0x7f00);
            }
            if ((GAME_VAR(uint32_t, Duel_ListState) & 0x7f00) >= 0x500)
                break;
        }
    }
    return 1;
}
