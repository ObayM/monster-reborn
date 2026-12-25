#include "../decomp.h"

/* scans the per-side slot table and returns the index of the first entry whose 12-bit id has type 0x16, else -1 */
GAME_FN(0x56d240, CDECLCALL, int32_t, sub_56d240, (uint32_t param)) {
    uint32_t e = param & 1u;
    uint32_t base = e * 0xd44u; /* 3396 bytes per side */
    int32_t i = 0;

    if (*(uint8_t *)(Player_HandCount + base) == 0) {
        return -1;
    }

    uint32_t addr = Player_Hand + base;
    for (;;) {
        uint32_t v = *(uint16_t *)addr & 0xfffu;
        if (v != 0) {
            uint32_t r = CALL(Card_Type, v);
            if ((uint16_t)r == 0x16) {
                return i;
            }
        }
        i++;
        addr += 4;
        if (i >= (int32_t)(uint32_t)*(uint8_t *)(Player_HandCount + base)) {
            break;
        }
    }
    return -1;
}
