#include "../decomp.h"

GAME_FN(0x57af30, CDECLCALL, uint32_t, sub_57af30, (uint16_t *param_1, uint32_t param_2)) {
    uint32_t side = param_2 & 0xff;
    uint32_t idx = (param_2 >> 8) & 0xff;
    uint32_t off = idx * 0x90 + (param_2 & 1) * 0xd44;
    uint32_t id = FIELD(uint16_t, (void *)0xa55d74, off) & 0xfff;

    if (idx >= 5)
        return 0;
    if (id == 0)
        return 0;

    if ((CALL(Card_GetId, id) & 0xffff) >= 0x780) {
        if ((CALL(Card_GetId, id) & 0xffff) <= 0x783)
            return 0;
    }

    if (CALL(sub_56c510, side, idx) == 0)
        return 0;

    if ((CALL(Bits_Get20, (uint32_t)*param_1) & 0xffff) == 0x16) {
        if (CALL(sub_56c460, side, idx) != 0)
            return 0;
    }

    return ((uint32_t)FIELD(uint8_t, (void *)0xa55d7a, off) >> 1) & 1;
}
