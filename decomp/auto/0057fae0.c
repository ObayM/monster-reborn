#include "../decomp.h"

/* classify a card/entity against a side/index table and a helper lookup */
GAME_FN(0x57fae0, CDECLCALL, uint32_t, sub_57fae0, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    const uint8_t *p = (const uint8_t *)param_1;
    uint32_t uVar2, uVar3, side, off;

    if (param_3 != 0) {
        return 0;
    }
    if ((*(const uint16_t *)(p + 2) & 0xfc0) != 0x480) {
        return 1;
    }
    uVar2 = p[0x10];
    uVar3 = p[0x11];
    side = uVar2 & 1;
    off = side * 0xd44u + uVar3 * 0x90u;

    if ((*(const uint32_t *)((const uint8_t *)Place_Card + off) & 0xfff) == 0) {
        return 1;
    }
    if ((*(const uint8_t *)((const uint8_t *)Place_Flags + off) & 1) != 0) {
        return 1;
    }
    if (CALL(Place_CanBeTargeted, uVar2, uVar3) == 0) {
        return 1;
    }
    if ((uint32_t)(p[2] & 1) != uVar2) {
        return 2;
    }
    return 1;
}
