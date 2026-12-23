#include "../decomp.h"

/* searches a per-selection/per-record table for an entry matching two bytes */
GAME_FN(0x56dc10, CDECLCALL, int32_t, FindTableEntry_56dc10, (uint32_t sel_in, uint32_t rec, uint32_t b0, uint32_t b1)) {
    uint32_t sel = sel_in & 1u;
    uint32_t base = rec * 0x90u + sel * 0xd44u;

    if ((*(uint32_t *)(uintptr_t)(0xa55d74u + base) & 0xfffu) == 0)
        return -1;

    uint32_t count = *(uint16_t *)(uintptr_t)(0xa55d7eu + base);
    if (count == 0)
        return -1;

    uint8_t *p = (uint8_t *)(uintptr_t)(0xa55dc0u + base);
    for (uint32_t i = 0; i < count; i++) {
        uint16_t w = *(uint16_t *)(p - 0x40);
        uint8_t b = *p;
        uint32_t nib = b & 0xfu;
        if (nib == 1 || nib == 2 || (nib >= 4 && nib <= 8)) {
            if ((uint32_t)(w & 0xff) == b0 && (uint32_t)(w >> 8) == b1)
                return (int32_t)i;
        }
        p += 2;
    }
    return -1;
}
