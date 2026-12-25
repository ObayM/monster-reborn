#include "../decomp.h"

/* checks game state flags and dispatches state update helpers */
GAME_FN(0x5bc620, THISCALL, uint32_t, sub_5bc620, (uint32_t this_val)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa577fa);
    uint32_t bVar1 = cl & 1u;
    uint32_t v = GAME_VAR(uint32_t, Duel_Seats);

    if ((v & 0x180u) == 0x80u) {
        return (v >> 9) & 1u;
    }

    if (((cl & 0x10u) != 0 &&
         (GAME_VAR(uint8_t, 0xa58260) & 0x20u) != 0) ||
        (GAME_VAR(uint8_t, Duel_Terrain) & 0x10u) != 0) {
        return 1;
    }

    if (CALL(sub_5bf9c0) != 0) return 0;
    if (CALL(RunQuestion_5bc9b0) != 0) return 0;
    if (CALL(RunAction_5ab820) != 0) return 0;
    if (CALL(Update_5b8c00) != 0) return 0;
    if (CALL(sub_5bbe40) != 0) return 0;
    if (CALL(sub_5ba060) != 0) return 0;
    if (CALL(sub_5bc050) != 0) return 1;

    v = GAME_VAR(uint32_t, Duel_Seats);

    uint32_t shifted = ((((v & 0xffu) >> 1) & 3u) >> (bVar1 & 31u));

    if ((shifted & 1u) != 0) {
        CALL(RunStep_5b7bd0);
        return 0;
    }

    if ((GAME_VAR(uint8_t, 0xa577fa) & 0x10u) != 0) {
        uint32_t inverted = (~v) & 1u;
        if (bVar1 == inverted) {
            CALL_CDECL(AT_sub_5a8e00);
            return 0;
        }
    }

    CALL(RunStep_5bc5d0);
    return 0;
}
