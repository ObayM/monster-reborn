#include "../decomp.h"

/* runs a chain of setup steps and per-player/slot init; returns 1 on any failure, 0 otherwise */
GAME_FN(0x5ba060, CDECLCALL, uint32_t, sub_5ba060, (void)) {
    uint32_t s, i, p, slot;
    uint8_t a = GAME_VAR(uint8_t, 0xa577fa);

    if ((a & 0x10) && (((GAME_VAR(uint8_t, Duel_Seats) ^ a) & 1) != 0)) {
        return 0;
    }
    if (CALL(sub_598d70)) return 1;
    CALL(sub_59ca20, 0xffffffff);
    if (CALL(sub_59cbb0)) return 1;
    if (CALL(sub_59d5f0)) return 1;
    if (CALL(sub_59cf30)) return 1;
    if (CALL(sub_59d790)) return 1;
    if (CALL(sub_59dab0)) return 1;
    if (CALL(sub_59d8f0)) return 1;
    if (CALL(sub_59cd70)) return 1;
    if ((GAME_VAR(uint8_t, Duel_Flags) & 1) == 0) {
        if (CALL(sub_59d090)) return 1;
    }

    for (i = 0; (int32_t)i < 2; i++) {
        s = (GAME_VAR(uint8_t, 0xa577fa) & 1) ^ i;
        if (CALL(sub_56d3f0, s)) {
            CALL(Player_SetFlagBit_579930, s, 3, 1);
            CALL(Player_SetFlagBit_579930, s, 4, 1);
        } else {
            CALL(Player_SetFlagBit_579930, s, 3, 0);
            if (GAME_VAR(uint8_t, Player_State + (s & 1) * 0xd44) & 0x10) {
                CALL(sub_5797e0, s);
            }
        }
    }

    for (p = 0; (int32_t)p < 2; p++) {
        uint32_t pl = (GAME_VAR(uint8_t, 0xa577fa) & 1) ^ p;
        uint32_t addr = Place_Flags + (pl & 1) * 0xd44;
        for (slot = 0; (int32_t)slot < 5; slot++) {
            if ((GAME_VAR(uint32_t, addr - 6) & 0xfff) != 0) {
                if ((GAME_VAR(uint8_t, addr) & 2) == 0) {
                    CALL(sub_574b80, pl, slot);
                }
                CALL(sub_574480, pl, slot);
                if (CALL(sub_5743f0, pl, slot)) return 1;
            }
            addr += 0x90;
        }
    }
    return 0;
}
