#include "../decomp.h"

/* increments a per-item counter / records the item once its threshold is met */
GAME_FN(0x5be9c0, CDECLCALL, void, sub_5be9c0, (uint32_t param)) {
    uint32_t idx = param & 0xffff;
    uint16_t uVar1;
    uint32_t ret;

    CALL_CDECL(0x5be820, param);

    uVar1 = (&GAME_VAR(uint16_t, 0xa53ccc))[idx];

    ret = CALL_CDECL(0x5be190, param);

    if (((int32_t)((uVar1 >> 12) & 3) < (int32_t)ret) &&
        (GAME_VAR(uint16_t, 0xa54f40) < 0xf)) {
        uint16_t count = GAME_VAR(uint16_t, 0xa54f40);
        uint32_t v;

        (&GAME_VAR(uint16_t, 0xa54f1e))[count & 0xffff] = (uint16_t)param;
        GAME_VAR(uint16_t, 0xa54f40) = (uint16_t)(count + 1);

        v = ((uVar1 & 0xf000u) + 0x1000u) ^ uVar1;
        v = (v & 0x3000u) ^ uVar1;
        (&GAME_VAR(uint16_t, 0xa53ccc))[idx] = (uint16_t)v;
    }
}
