#include "../decomp.h"

/* checks a card/unit state table entry and card id; returns 1 when valid */
GAME_FN(0x57b730, CDECLCALL, uint32_t, sub_57b730_57b730, (uint32_t param_1, uint32_t param_2)) {
    uint32_t hi = (param_2 >> 8) & 0xff;
    uint32_t lo = param_2 & 0xff;
    uint32_t sel = (uint32_t)*(uint8_t *)(param_1 + 2) & 1;
    uint32_t idx;
    uint32_t id;

    if (CALL_CDECL(0x56a140, sel, lo, hi) == 0)
        return 0;

    idx = hi * 0x90 + (lo & 1) * 0xd44;
    if ((*(uint8_t *)(0x00a55d7a + idx) & 2) == 0)
        return 0;

    id = CALL_CDECL(0x4022e0, (uint32_t)*(uint16_t *)(0x00a55d74 + idx) & 0xfff) & 0xffff;
    if (id != 0x39 && id != 0x76d)
        return 0;
    return 1;
}
