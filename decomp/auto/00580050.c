#include "../decomp.h"

GAME_FN(0x580050, CDECLCALL, uint32_t, CanUse_OncePerTurn, (uint32_t param1, uint32_t param2, uint32_t param3)) {
    if (param3 != 0) {
        return 0;
    }
    uint32_t word = ((const uint16_t *)(uintptr_t)param1)[1]; /* [param1 + 2] */
    uint32_t bit0 = word & 1;
    uint32_t bits = (word >> 1) & 0x1f;
    uint32_t off = bit0 * 0xd44u + bits * 0x90u;
    uint16_t v = *(const uint16_t *)(uintptr_t)(ADDR(Place_Flags) + off);
    return ((uint32_t)v >> 9) & 1;
}
