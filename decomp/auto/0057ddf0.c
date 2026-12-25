#include "../decomp.h"

GAME_FN(0x57ddf0, CDECLCALL, uint32_t, Cost_FireSorcerer, (uint8_t *obj)) {
    uint32_t flag = *(uint8_t *)(obj + 2) & 1;
    CALL(Question_RandomHandCard, flag, 2);
    return 1;
}
