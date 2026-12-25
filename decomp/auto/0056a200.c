#include "../decomp.h"

GAME_FN(0x56a200, CDECLCALL, int32_t, Field_CountTributesForSummon, (uint32_t param_1, uint32_t param_2)) {
    int32_t total = 0;
    int32_t r = (int32_t)CALL(Field_CountActiveBoth, 0x58a);
    if (0 < r) {
        return 0;
    }
    for (uint32_t side = 0; (int32_t)side < 2; side++) {
        uint32_t base = ADDR(Place_Card) + (side & 1) * 0x351 * 4;
        for (int32_t slot = 0; slot < 5; slot++) {
            uint32_t addr = base + (uint32_t)slot * 0x90;
            if ((GAME_VAR(uint32_t, addr) & 0xfff) != 0) {
                uint32_t key = (((uint32_t)slot & 0xff) << 8) | (side & 0xff);
                if (key != param_2) {
                    total += (int32_t)CALL(Place_CanTributeForSummon, param_1, side, (uint32_t)slot);
                }
            }
        }
    }
    return total;
}
