#include "../decomp.h"

/* checks a per-type flag and a game condition, returning whether the condition count is non-positive */
GAME_FN(0x582ed0, CDECLCALL, uint32_t, sub_582ed0, (uint8_t *param1, uint32_t param2, uint32_t param3)) {
    uint32_t idx;
    uint32_t offset;
    (void)param2;
    if (param3 != 0) {
        return 0;
    }
    idx = param1[2] & 1;
    offset = idx * 3396u;
    if ((&GAME_VAR(uint8_t, Player_HandCount))[offset] == 0) {
        return 0;
    }
    return (int32_t)CALL(Field_CountActiveBoth, 0x453) <= 0;
}
