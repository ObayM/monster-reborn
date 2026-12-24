#include "../decomp.h"

/* scans the global per-slot table for a side-mismatched, flagged entry whose card passes the checks */
GAME_FN(0x5b2310, CDECLCALL, uint32_t, sub_5b2310, (uint8_t *param_1)) {
    uint32_t i;

    if ((GAME_VAR(uint32_t, 0xa55c94) & 0x7f00) == 0)
        return 0;

    for (i = 0; i < ((GAME_VAR(uint32_t, 0xa55c94) >> 8) & 0x7f); i++) {
        uint8_t b = *(uint8_t *)(0xa55c96 + i);
        uint32_t w, side, idx, off, id;

        if (b < 5 || b > 7)
            continue;

        w = *(uint16_t *)(0xa55ca8 + i * 4);
        if (((w >> 8) & 1) == (uint32_t)(param_1[2] & 1))
            continue;

        side = (w >> 8) & 1;
        idx = (w >> 9) & 0xf;
        off = side * 0xd44 + idx * 0x90;

        if ((*(uint8_t *)(0xa55d7a + off) & 2) == 0)
            continue;

        if (CALL_CDECL(0x56c510, side, idx) == 0)
            continue;

        if ((int32_t)CALL_CDECL(0x56f690, side, idx) > 0x7d0)
            continue;

        id = CALL_CDECL(0x4022e0, *(uint16_t *)(0xa55d74 + off) & 0xfff);
        if (CALL_CDECL(0x569300, side, id) != 0)
            return 1;
    }
    return 0;
}
