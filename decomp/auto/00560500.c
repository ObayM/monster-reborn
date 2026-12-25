#include "../decomp.h"

GAME_FN(0x560500, CDECLCALL, uint32_t, Parse_QuotedInt, (uint32_t *param_1, uint32_t *param_2)) {
    uint32_t r;
    uint32_t v;
    int32_t sign;
    uint8_t c;

    r = CALL(Parse_SkipSpace, param_1);
    if (r != 0) {
        return 0xffffffffu;
    }

    if (*(uint8_t *)*param_1 != '"') {
        return 3;
    }

    *param_1 = *param_1 + 1;
    *param_2 = 0;

    sign = 1;
    c = *(uint8_t *)*param_1;
    if (c == '+') {
        *param_1 = *param_1 + 1;
    } else if (c == '-') {
        sign = -1;
        *param_1 = *param_1 + 1;
    }

    r = 1;
    c = *(uint8_t *)*param_1;
    while ((int8_t)c >= 0x30 && (int8_t)c <= 0x39) {
        r = 0;
        v = *param_2;
        *param_2 = (uint32_t)(int8_t)c - 0x30u + v * 10u;
        v = *param_1;
        *param_1 = v + 1;
        c = *(uint8_t *)(v + 1);
    }

    *param_2 = *param_2 * (uint32_t)sign;

    if (*(uint8_t *)*param_1 == '"') {
        *param_1 = *param_1 + 1;
        return r;
    }
    return 3;
}
