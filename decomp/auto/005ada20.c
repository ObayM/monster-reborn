#include "../decomp.h"

/* updates a packed set of display/state globals from the given parameters */
GAME_FN(0x5ada20, CDECLCALL, uint32_t, sub_5ada20, (uint32_t param_1, uint32_t *param_2, uint32_t param_3, uint32_t param_4, uint32_t param_5, int32_t param_6, uint32_t param_7)) {
    uint32_t uVar1 = CALL(Field_FindFreeZone, param_1);
    if ((int32_t)uVar1 < 0) {
        return uVar1;
    }

    int32_t p6 = param_6;
    if (p6 == -1) {
        uVar1 = param_7;
        p6 = 0;
    }

    uint32_t ecxVar;
    if (CALL(Field_CountActiveBoth, 0x47f) == 0) {
        ecxVar = param_3;
    } else {
        ecxVar = 1;
    }
    ecxVar &= 1;

    uint32_t eax80 = GAME_VAR(uint32_t, 0xa55080);
    eax80 &= 0xffffffc0u;
    eax80 ^= (param_1 & 1u);
    eax80 |= (uVar1 & 0x1fu) << 1;
    eax80 &= 0xf1ff003fu;

    uint32_t esi = (param_7 << 4) + (uint32_t)p6;
    esi = (esi << 6) & 0x3fc0u;
    esi ^= eax80;

    uint32_t old84 = GAME_VAR(uint32_t, 0xa55084);
    uint32_t t = (param_4 & 1u) << 1;
    t |= ecxVar;
    t <<= 14;
    esi |= t;

    GAME_VAR(uint32_t, 0xa55080) = esi;

    uint32_t srcFirst = *param_2;
    GAME_VAR(uint32_t, 0xa55084) = (old84 & 0xffff0000u) | (srcFirst & 0xfffu);

    (void)CALL(CopyWord_5675c0, (uint32_t *)0xa55088, param_2);

    uint16_t v = GAME_VAR(uint16_t, 0xa5508e);
    v = (uint16_t)((v & 0xfff3u) | 0x10u);
    GAME_VAR(uint16_t, 0xa5508e) = v;

    uint16_t v5 = (uint16_t)(param_5 | 4u);
    GAME_VAR(uint16_t, 0xa5508c) = v5;
    if (p6 == 0xe) {
        v5 = (uint16_t)(v5 | 0x20u);
        GAME_VAR(uint16_t, 0xa5508c) = v5;
    }

    return CALL(sub_5ad8c0);
}
