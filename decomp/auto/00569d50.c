#include "../decomp.h"

GAME_FN(0x569d50, CDECLCALL, uint32_t, Field_CountMonsters, (uint32_t side)) {
    uint32_t count = 0;
    uint32_t addr = ADDR(Place_Card) + (side & 1) * 0x351 * 4;
    int i;
    for (i = 0; i < 5; i++) {
        if (GAME_VAR(uint32_t, addr) & 0xfff) {
            count++;
        }
        addr += 0x90;
    }
    return count & 0xffff;
}
