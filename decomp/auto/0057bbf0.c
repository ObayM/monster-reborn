#include "../decomp.h"

/* validates a card/parameter pair against side, table and card ID ranges */
GAME_FN(0x57bbf0, CDECLCALL, uint32_t, sub_57bbf0, (uint32_t param_1, uint32_t param_2)) {
    uint32_t side = param_2 & 0xff;
    uint32_t idx = (param_2 >> 8) & 0xff;
    uint32_t bit = side & 1;

    uint32_t value = *(uint16_t *)(0xa55d74 + idx * 144 + bit * 3396);
    value &= 0xfff;

    if (CALL_CDECL(0x56c510, side, idx) == 0)
        return 0;

    if (side != (*(uint8_t *)(param_1 + 2) & 1))
        return 0;

    if (!(idx < 5))
        return 0;

    if (value == 0)
        return 0;

    uint32_t id = (uint16_t)CALL_CDECL(0x4022e0, value);
    if (id >= 0x780) {
        id = (uint16_t)CALL_CDECL(0x4022e0, value);
        if (id <= 0x783)
            return 0;
    }

    return 1;
}
