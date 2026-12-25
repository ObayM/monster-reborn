#include "../decomp.h"

/* checks player state via two card lookups / a flag, then scans a per-player card table for id 0x1da; falls back to another helper */
GAME_FN(0x5af370, CDECLCALL, uint32_t, sub_5af370, (uint32_t param_1)) {
    uint8_t *cntp;
    uint16_t *tbl;
    uint32_t base;
    uint32_t i;
    uint8_t cnt;

    if (((int32_t)CALL(Hand_FindKind, param_1, 0x3f0) >= 0) ||
        ((int32_t)CALL(Hand_FindKind, param_1, 0x488) >= 0) ||
        (CALL(CardProbe_Check, param_1, 0x447) != 0)) {
        if ((int32_t)CALL(Field_CountFreeZones, param_1) > 0) {
            uint32_t r = CALL(SelectBestEntry_5af1d0, 0x00a55d64u, param_1);
            if ((int32_t)r >= 0)
                return r;
        }
    }

    base = (param_1 & 1) * 0xd44u;
    cntp = (uint8_t *)Player_HandCount + base;
    tbl = (uint16_t *)Player_Hand + (base >> 1);
    cnt = *cntp;
    if (cnt != 0) {
        i = 0;
        for (;;) {
            uint32_t v = tbl[i * 2] & 0xfff;
            uint32_t id = CALL(Card_Kind, v);
            if ((uint16_t)id == 0x1da)
                return i;
            cnt = *cntp;
            i++;
            if ((int32_t)i >= (int32_t)(uint32_t)cnt)
                break;
        }
    }
    return CALL(sub_5aef60, 0x00a55d64u, param_1);
}
