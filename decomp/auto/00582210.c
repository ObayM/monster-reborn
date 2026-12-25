#include "../decomp.h"

GAME_FN(0x582210, CDECLCALL, uint32_t, CanUse_Makiu, (uint32_t param_1)) {
    uint8_t b;
    int32_t r;
    if ((FIELD(uint8_t, (void *)ADDR(Duel_Turn), 2) & 0xe) != 4) {
        return 0;
    }
    b = FIELD(uint8_t, (void *)param_1, 2) & 1;
    r = (int32_t)CALL(Field_CountMonstersIf, (uint32_t)(1 - b), 1, 0);
    return (r > 0) ? 1 : 0;
}
