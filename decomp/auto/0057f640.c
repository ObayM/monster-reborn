#include "../decomp.h"

GAME_FN(0x57f640, CDECLCALL, int32_t, CanUse_ElegantEgotist, (uint32_t param)) {
    uint32_t flag = *(uint8_t *)(param + 2) & 1;

    if (CALL(Player_CanSpecialSummon, flag) == 0)
        return 0;

    flag = *(uint8_t *)(param + 2) & 1;
    if (CALL(Field_CountFreeZones, flag) == 0)
        return 0;

    uint32_t a = CALL(Field_CountFaceUpBoth, 0x4e1);
    uint32_t b = CALL(Field_CountFaceUpBoth, 0x3d);
    return (a + b) != 0;
}
