#include "../decomp.h"

/* scans slots from the current index in DAT_00a57800 up to 0x400, claims the first that passes the check, then advances the index */
static void AdvanceIdx_5a4480(void) {
    uint32_t v = GAME_VAR(uint32_t, Duel_ListState);
    uint32_t x = ((((v & 0xff00) + 0x100) ^ v) & 0x7f00);
    GAME_VAR(uint16_t, Duel_ListState) ^= (uint16_t)x;
}

GAME_FN(0x5a4480, CDECLCALL, uint32_t, EndPhase_SusaSoldier, (uint32_t p)) {
    uint32_t st = GAME_VAR(uint32_t, Duel_ListState);
    while ((st & 0x7f00) <= 0x400) {
        uint32_t idx = (st >> 8) & 0x7f;
        uint32_t val = GAME_VAR(uint32_t, Place_Card + idx * 0x90 + (p & 1) * 0xd44) & 0xfff;
        if (CALL(Place_HasActive, p, idx, 0x16) != 0) {
            CALL(Event_ShowEffect, p, val, idx);
            CALL(Place_ReturnToHand, p, idx, 0, 0);
            AdvanceIdx_5a4480();
            return 0;
        }
        AdvanceIdx_5a4480();
        st = GAME_VAR(uint32_t, Duel_ListState);
    }
    return 1;
}
