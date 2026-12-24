#include "../decomp.h"

/* toggles bit 7 of a per-index flag byte and returns 0x4000/0x8000 based on the previous bit */
GAME_FN(0x5cfd09, CDECLCALL, int32_t, sub_5cfd09, (int32_t idx, int32_t mode)) {
    uint32_t *table = &GAME_VAR(uint32_t, 0xa585c0);
    uint32_t base = table[idx >> 5];
    uint8_t *flag = (uint8_t *)(base + 4 + (idx & 0x1f) * 0x24);
    uint8_t old = *flag;
    uint8_t now;

    if (mode == 0x8000) {
        now = (uint8_t)(old & 0x7f);
    } else if (mode == 0x4000) {
        now = (uint8_t)(old | 0x80);
    } else {
        uint32_t err = CALL_CDECL(0x5c8513);
        *(uint32_t *)err = 0x16;
        return -1;
    }

    *flag = now;
    return (int32_t)(((0u - (uint32_t)((old & 0x80) != 0)) & 0xffffc000u) + 0x8000u);
}
