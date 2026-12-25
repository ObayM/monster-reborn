#include "../decomp.h"

/* Checks a per-side word table and, if above a threshold, whether more than two active slots exist. */
GAME_FN(0x5b5ba0, CDECLCALL, uint32_t, CheckSideThreshold_5b5ba0, (uint8_t *param)) {
    uint32_t side = param[2] & 1;
    uint32_t a = (0xffffffffu - side) & 1;
    uint16_t value = (&GAME_VAR(uint16_t, Player_LifePoints))[a * 0x6a2];

    if (value <= 0x4b0) {
        return 1;
    }
    return (int32_t)CALL(Field_CountMonsters, side) > 2;
}
