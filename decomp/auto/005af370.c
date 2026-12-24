#include "../decomp.h"

/* checks player state via two card lookups / a flag, then scans a per-player card table for id 0x1da; falls back to another helper */
GAME_FN(0x5af370, CDECLCALL, uint32_t, sub_5af370, (uint32_t param_1)) {
    uint8_t *cntp;
    uint16_t *tbl;
    uint32_t base;
    uint32_t i;
    uint8_t cnt;

    if (((int32_t)CALL_CDECL(0x56d340, param_1, 0x3f0) >= 0) ||
        ((int32_t)CALL_CDECL(0x56d340, param_1, 0x488) >= 0) ||
        (CALL_CDECL(0x5b3c30, param_1, 0x447) != 0)) {
        if ((int32_t)CALL_CDECL(0x56a000, param_1) > 0) {
            uint32_t r = CALL_CDECL(0x5af1d0, 0x00a55d64u, param_1);
            if ((int32_t)r >= 0)
                return r;
        }
    }

    base = (param_1 & 1) * 0xd44u;
    cntp = (uint8_t *)0x00a55d68u + base;
    tbl = (uint16_t *)0x00a56434u + (base >> 1);
    cnt = *cntp;
    if (cnt != 0) {
        i = 0;
        for (;;) {
            uint32_t v = tbl[i * 2] & 0xfff;
            uint32_t id = CALL_CDECL(0x4022e0, v);
            if ((uint16_t)id == 0x1da)
                return i;
            cnt = *cntp;
            i++;
            if ((int32_t)i >= (int32_t)(uint32_t)cnt)
                break;
        }
    }
    return CALL_CDECL(0x5aef60, 0x00a55d64u, param_1);
}
