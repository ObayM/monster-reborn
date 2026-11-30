#include "../decomp.h"

/* counts how many of 5 slots (stride 0x90) for side (param&1) have nonzero low 12 bits */
GAME_FN(0x569d50, CDECLCALL, uint32_t, CountActiveSlots_569d50, (uint32_t side)) {
    uint32_t count = 0;
    uint32_t addr = 0xa55d74 + (side & 1) * 0x351 * 4;
    int i;
    for (i = 0; i < 5; i++) {
        if (GAME_VAR(uint32_t, addr) & 0xfff) {
            count++;
        }
        addr += 0x90;
    }
    return count & 0xffff;
}
