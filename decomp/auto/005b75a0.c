#include "../decomp.h"

/* checks game state for the current side and dispatches a selection; returns 1 if already marked, else 0 */
GAME_FN(0x5b75a0, CDECLCALL, uint32_t, sub_5b75a0, (void)) {
    uint32_t side;
    int32_t idx;
    uint32_t entry, r;
    uint8_t *row;

    if (GAME_VAR(uint8_t, 0xa579a2) != 0) {
        return 1;
    }

    side = GAME_VAR(uint8_t, 0xa577fa) & 1;
    if (CALL(sub_5ae390, side) != 0) {
        side = GAME_VAR(uint8_t, 0xa577fa) & 1;
        row = (uint8_t *)(uintptr_t)(Player_State + side * 0xd44);
        if ((FIELD(uint32_t, row, 0) & 0x20000) == 0) {
            if (CALL(Player_CanNormalSummon, side) != 0 ||
                CALL(Player_CanSetMonster, GAME_VAR(uint8_t, 0xa577fa) & 1) != 0) {
                idx = (int32_t)CALL(sub_5b16c0, GAME_VAR(uint8_t, 0xa577fa) & 1);
                if (idx < 0) {
                    GAME_VAR(uint8_t, 0xa579a2) = (uint8_t)(GAME_VAR(uint8_t, 0xa579a2) + 1);
                    return 0;
                }
                side = GAME_VAR(uint8_t, 0xa577fa) & 1;
                row = (uint8_t *)(uintptr_t)(Player_State + side * 0xd44);
                entry = FIELD(uint32_t, row, 4 + idx * 4) & 0xfff;
                r = CALL(sub_5ae270, side, entry, 0, 0);
                if (CALL(sub_5b6ff0, GAME_VAR(uint8_t, 0xa577fa) & 1, (uint32_t)idx, r) == 0) {
                    return 0;
                }
            }
        }
    }
    GAME_VAR(uint8_t, 0xa579a2) = (uint8_t)(GAME_VAR(uint8_t, 0xa579a2) + 1);
    return 0;
}
