#include "../decomp.h"

/* Checks a record's type, two differing bytes, and a bit in a lookup table */
GAME_FN(0x582140, CDECLCALL, uint32_t, sub_582140, (uint8_t *obj)) {
    uint16_t u = *(uint16_t *)(obj + 2);

    if ((u & 0xfc0) != 0x4c0)
        return 0;
    if (*(uint8_t *)(obj + 0x10) == *(uint8_t *)(obj + 0x12))
        return 0;

    uint32_t index = (uint32_t)(u & 1) * 0xd44u
                   + (uint32_t)((u >> 1) & 0x1f) * 0x90u;

    if ((*(uint8_t *)((uint8_t *)Place_Flags + index) & 1) == 0)
        return 0;

    return 1;
}
