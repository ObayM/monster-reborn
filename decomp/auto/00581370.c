#include "../decomp.h"

GAME_FN(0x581370, CDECLCALL, uint32_t, CanUse_CurseOfFiend, (uint8_t *param1, uint32_t param2, uint32_t param3)) {
    uint32_t side;
    uint32_t count;

    (void)param2;
    if (param3 != 0) {
        return 0;
    }
    if ((GAME_VAR(uint8_t, Duel_Phase) & 0x0e) != 2) {
        return 0;
    }

    side = param1[2] & 1;
    count = CALL(Field_CountMonsters, side);
    if ((int32_t)count > 0) {
        return 1;
    }

    side = 1 - (param1[2] & 1);
    count = CALL(Field_CountMonsters, side);
    return ((int32_t)count > 0) ? 1 : 0;
}
