#include "../decomp.h"

/* rebuilds a 5-bit mask at +0xa of the per-side block (stride 0xd44) from FUN_0056b730 results, preserving the u16 at +0xc */
GAME_FN(0x5a0d60, CDECLCALL, void, sub_5a0d60, (uint32_t base, uint32_t side, uint32_t unused, int32_t clear)) {
    char *p = (char *)base + (side & 1) * 0xd44;
    uint16_t saved = FIELD(uint16_t, p, 0xc);
    int32_t i = 0;
    FIELD(uint16_t, p, 0xa) = 0;
    if (clear != 0) {
        FIELD(uint16_t, p, 0xc) = 0;
    }
    do {
        uint32_t r = CALL(Monster_CanAttack, side, i, 1);
        if (r != 0) {
            FIELD(uint16_t, p, 0xa) = (uint16_t)(FIELD(uint16_t, p, 0xa) | (uint16_t)(1u << (i & 31)));
        }
        i++;
    } while (i < 5);
    FIELD(uint16_t, p, 0xc) = saved;
}
