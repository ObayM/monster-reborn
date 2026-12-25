#include "../decomp.h"

/* looks up a per-side record indexed by param_2's fields and tests flag bits against an object byte */
GAME_FN(0x57ada0, CDECLCALL, uint32_t, sub_57ada0, (uint8_t *param_1, uint32_t param_2)) {
    uint32_t uVar1 = (param_2 >> 8) & 0xff;
    uint32_t lo = param_2 & 0xff;
    uint32_t offset;
    uint16_t w;

    if ((int32_t)uVar1 >= 5) {
        return 0;
    }
    offset = 0x90 * uVar1 + 0xd44 * (param_2 & 1);
    if ((*(uint32_t *)(Place_Card + offset) & 0xfff) == 0) {
        return 0;
    }
    if ((param_1[2] & 1) == lo) {
        return 0;
    }
    w = *(uint16_t *)(Place_Flags + offset);
    if ((w & 2) == 0) {
        return 0;
    }
    return (~(uint32_t)(w & 0xff)) & 1;
}
