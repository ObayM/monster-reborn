#include "../decomp.h"

/* checks whether a card/side combination satisfies an attack/condition test */
GAME_FN(0x57b860, CDECLCALL, uint32_t, sub_57b860, (uint32_t param_1, uint32_t param_2)) {
    uint32_t low = param_2 & 0xff;
    uint32_t side = (param_2 >> 8) & 0xff;
    uint32_t bit = param_2 & 1;
    uint32_t off = side * 0x90 + bit * 0xd44;
    uint16_t w = *(uint16_t *)(uintptr_t)(0xa55d74 + off);
    uint32_t idx = w & 0xfff;
    uint8_t flag = *(uint8_t *)(param_1 + 2);

    if (low != (uint32_t)(flag & 1)) return 0;
    if ((int32_t)side >= 5) return 0;
    if ((*(uint8_t *)(uintptr_t)(0xa55d7a + off) & 2) == 0) return 0;
    if (idx == 0) return 0;

    if (CALL_CDECL(0x56c510, low, side) == 0) return 0;

    if ((uint16_t)CALL_CDECL(0x4022e0, idx) == 0x15) return 1;

    if ((uint16_t)CALL_CDECL(0x56f6d0, low, side) == 0x13) return 1;

    return 0;
}
