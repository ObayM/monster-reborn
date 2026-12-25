#include "../decomp.h"

/* builds the 0xa55080..0xa5508f state block from the given parameters and applies it */
GAME_FN(0x5adb10, CDECLCALL, void, sub_5adb10,
        (uint32_t side, uint32_t *src, uint32_t param3, uint32_t param4, int32_t param5, uint32_t param6)) {
    int32_t res = (int32_t)CALL(Field_FindFreeZone, side);
    if (res >= 0) {
        uint32_t uVar1 = (uint32_t)res;
        if (param5 == -1) {
            param5 = 0;
            uVar1 = param6;
        }
        int32_t c = (int32_t)CALL(Field_CountActiveBoth, 0x47f);
        uint32_t uVar3 = (c == 0) ? param3 : 1;

        uint32_t eax = GAME_VAR(uint32_t, 0xa55080) & 0xffffffc0;
        eax ^= (side & 1);
        eax |= ((uVar1 & 0x1f) << 1);
        eax &= 0xf1ff003f;

        uint32_t edx = GAME_VAR(uint32_t, 0xa55084) & 0xffff0000;

        uint32_t esi = ((((param6 << 4) + (uint32_t)param5) << 6) & 0x3fc0);
        uint32_t ecx = uVar3 & 1;
        esi ^= eax;
        ecx <<= 14;
        esi |= ecx;

        GAME_VAR(uint32_t, 0xa55080) = esi;

        uint32_t lo = (*src) & 0xfff;
        GAME_VAR(uint32_t, 0xa55084) = lo | edx;

        CALL(CopyWord_5675c0, (uint32_t *)0xa55088, src);

        uint16_t w = GAME_VAR(uint16_t, 0xa5508e);
        w = (uint16_t)((w & 0xfff7) | 0x14);
        GAME_VAR(uint16_t, 0xa5508e) = w;

        uint16_t v = (uint16_t)(param4 | 4);
        GAME_VAR(uint16_t, 0xa5508c) = v;
        if (param5 == 0xe) {
            v = (uint16_t)(v | 0x20);
            GAME_VAR(uint16_t, 0xa5508c) = v;
        }

        CALL(sub_5ad8c0);
    }
}
