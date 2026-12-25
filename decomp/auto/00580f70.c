#include "../decomp.h"

/* checks a flagged object's state against a table and delegates to Field_CountTributes */
GAME_FN(0x580f70, CDECLCALL, int32_t, sub_580f70, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t flags;
    uint32_t uVar4;
    uint32_t uVar1;
    uint32_t w;
    uint32_t v;
    uint32_t entry;
    uint32_t a;
    uint32_t b;
    int32_t r;

    (void)param_2;

    flags = *(const uint16_t *)(uintptr_t)(param_1 + 0x10);
    uVar4 = (flags >> 8) & 1;
    uVar1 = (flags >> 9) & 0xf;

    if (param_3 != 0) {
        return 0;
    }

    w = *(const uint16_t *)(uintptr_t)(param_1 + 2);
    v = (w >> 6) & 0x3f;
    if (v < 0x20 || v > 0x22) {
        return 0;
    }
    if ((int32_t)uVar1 > 0xa) {
        return 0;
    }

    entry = *(const uint32_t *)(uintptr_t)(Place_Card + 144u * uVar1 + 3396u * uVar4);
    if ((entry & 0xfff) == 0) {
        return 0;
    }

    a = w & 1;
    b = ((uVar1 & 0xff) << 8) | (uVar4 & 0xff);
    r = (int32_t)CALL(Field_CountTributes, a, b);
    return r != 0 ? 1 : 0;
}
