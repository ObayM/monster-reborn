#include "../decomp.h"

/* validates an entity's packed word against a lookup table and triggers state 2 when matched */
GAME_FN(0x58b930, CDECLCALL, uint32_t, sub_58b930, (const uint8_t *param_1)) {
    uint32_t eax = 0;

    if ((param_1[4] & 4) == 0) {
        uint16_t w = *(const uint16_t *)(param_1 + 2);
        uint32_t parity = (uint32_t)(w & 1);
        uint32_t index = (uint32_t)((w >> 1) & 0x1f);
        uint32_t value = ((const uint32_t *)0x00a55d74)[index * 36 + parity * 849];

        eax = value & 0xfff;
        if ((uint16_t)eax == *(const uint16_t *)param_1 &&
            (w & 0x3000) == 0x1000) {
            eax = CALL_CDECL(0x578b60, parity, 2);
        }
    }

    return eax & 0xffff0000u;
}
