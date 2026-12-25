#include "../decomp.h"

/* looks up a bit in a table from the low 6 bits of a 16-bit field */
GAME_FN(0x57f5c0, CDECLCALL, uint32_t, sub_57f5c0, (uint8_t *param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t w;
    uint32_t index;
    uint8_t value;

    if (param_3 != 0) {
        return 0;
    }

    w = *(uint16_t *)(param_1 + 2);
    index = ((w >> 1) & 0x1f) * 0x90u + (w & 1) * 0xd44u;
    value = *(const uint8_t *)(Place_Flags + index);
    return (uint32_t)((value >> 1) & 1);
}
