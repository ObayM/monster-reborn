#include "../decomp.h"

/* Validates a card byte pair against the indexed condition table. */
GAME_FN(0x57a6e0, CDECLCALL, uint32_t, CheckCardCondition_57a6e0,
        (uint8_t *param_1, uint32_t param_2)) {
    uint32_t low = param_2 & 0xff;
    uint32_t hi = (param_2 >> 8) & 0xff;
    uint32_t sel = low & 1;
    uint32_t off = hi * 0x90 + sel * 0xd44;
    uint8_t *table = (uint8_t *)0xa55d74;
    uint32_t v = FIELD(uint16_t, table, off) & 0xfff;

    if (v == 0)
        return 0;
    if (hi < 5 || hi > 10)
        return 0;

    if ((table[off + 6] & 2) != 0) {
        if ((CALL_CDECL(0x4025d0, v) & 0xffff) == 0x15)
            return 0;
    }

    if ((CALL_CDECL(0x4022e0, (uint32_t)FIELD(uint16_t, param_1, 0)) & 0xffff) != 0x3f1)
        return 1;

    uint32_t w = FIELD(uint16_t, param_1, 2);
    if (low != (w & 1))
        return 1;
    if (hi != ((w >> 1) & 0x1f))
        return 1;

    return 0;
}
