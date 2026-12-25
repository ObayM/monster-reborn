#include "../decomp.h"

GAME_FN(0x5800a0, CDECLCALL, uint32_t, CanUse_ParasiteParacide, (void *param)) {
    uint32_t u = *(uint16_t *)((uint8_t *)param + 2);
    uint32_t *table = &GAME_VAR(uint32_t, Place_Card);

    if ((u & 0x3000) != 0x2000) {
        uint32_t index = ((u >> 1) & 0x1f) * 36 + (u & 1) * 849;
        if ((table[index] & 0xfff) == 0) {
            return 0;
        }
    }
    return 1;
}
