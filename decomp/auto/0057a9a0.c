#include "../decomp.h"

/* Validates a side/index pair and checks a per-side table entry. */
GAME_FN(0x57a9a0, CDECLCALL, uint32_t, sub_57a9a0_57a9a0, (uint16_t *param_1, uint32_t param_2)) {
    uint32_t side = param_2 & 0xffu;
    uint32_t idx = (param_2 >> 8) & 0xffu;
    uint32_t r;
    uint32_t bits;
    uint32_t value;

    if ((int32_t)idx >= 5)
        return 0;

    r = CALL_CDECL(0x56c510, side, idx);
    if (r == 0)
        return 0;

    bits = CALL_CDECL(0x4025d0, (r & 0xffff0000u) | (uint32_t)*param_1);
    if ((bits & 0xffffu) == 0x16) {
        if (CALL_CDECL(0x56c460, side, idx) != 0)
            return 0;
    }

    value = (&GAME_VAR(uint32_t, 0xa55d74))[idx * 0x24u + (side & 1u) * 0x351u];
    return (value & 0xfffu) != 0 ? 1u : 0u;
}
