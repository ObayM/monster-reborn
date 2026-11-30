#include "../decomp.h"

/* Builds input/button bitmask globals (0xa54e54, 0xa54e58) and a few timing/field values from the input objects */
GAME_FN(0x5beee0, CDECLCALL, void, Input_UpdateState_5beee0, (void)) {
    uint32_t objptr = GAME_VAR(uint32_t, 0xa53754);
    uint32_t base = GAME_VAR(uint32_t, 0x5f2fb8);
    uint32_t ebx = 0;
    uint32_t ebp = base + 0x410;
    uint32_t esi = base + 0x248;
    uint32_t edi = GAME_VAR(uint32_t, 0x5f2fdc);
    uint8_t fa = 0, fb = 0;
    uint32_t t4 = 0, t8 = 0;
    uint32_t l16 = 0, l20 = 0;
    uint32_t i;

    CALL_THIS(((uint32_t *)GAME_VAR(uint32_t, esi))[0x14 / 4], esi, (uint32_t)&fa, (uint32_t)&fb);

    if (edi != 0) {
        uint16_t *p = (uint16_t *)CALL_THIS(0x418b50, edi, (uint32_t)&t4);
        uint32_t w;
        *(uint16_t *)&t4 = *p;
        w = t4 & 0xffff;
        GAME_VAR(uint32_t, 0xa55044) = w & 1;
        GAME_VAR(uint32_t, 0xa5504c) = (w >> 6) & 0xff;
        GAME_VAR(uint32_t, 0xa55048) = (w >> 1) & 0x1f;
        FIELD(uint8_t, objptr, 4) = 1;
    } else {
        int32_t r;
        CALL_THIS(((uint32_t *)GAME_VAR(uint32_t, esi))[4 / 4], esi, (uint32_t)&l20, (uint32_t)&l16);
        r = (int32_t)CALL_CDECL(0x45c3f0, l20, l16);
        if (r >= 0) {
            uint32_t bl = ((uint32_t)r >> 8) & 0xff;
            GAME_VAR(uint32_t, 0xa55044) = (uint32_t)r & 0xff;
            if (bl < 10) {
                GAME_VAR(uint32_t, 0xa55048) = (bl / 5) * 5;
                GAME_VAR(uint32_t, 0xa5504c) = bl % 5;
            } else {
                GAME_VAR(uint32_t, 0xa55048) = bl;
                GAME_VAR(uint32_t, 0xa5504c) = 0;
            }
            ebx = t4;
        }
        FIELD(uint8_t, objptr, 4) = 0;
    }

    if (fa != 0) {
        t4 = 0x200;
        ebx = t4;
    }
    if ((uint8_t)CALL_THIS(((uint32_t *)GAME_VAR(uint32_t, esi))[0x34 / 4], esi) != 0)
        ebx |= 0x100;

    if ((uint8_t)CALL_THIS(0x5664a0, ebp, 0)) ebx |= 0x2;
    if ((uint8_t)CALL_THIS(0x5664a0, ebp, 1)) ebx |= 0x40;
    if ((uint8_t)CALL_THIS(0x5664a0, ebp, 2)) ebx |= 0x80;
    if ((uint8_t)CALL_THIS(0x5664a0, ebp, 3)) ebx |= 0x20;
    if ((uint8_t)CALL_THIS(0x5664a0, ebp, 4)) ebx |= 0x10;
    if ((uint8_t)CALL_THIS(0x5664a0, ebp, 5)) ebx |= 0x8;
    if ((uint8_t)CALL_THIS(0x5664a0, ebp, 6)) ebx |= 0x1;
    for (i = 0; (int32_t)i < 0xc; i++) {
        if ((uint8_t)CALL_THIS(0x5664a0, ebp, i + 7))
            ebx |= 0x10000u << (i & 31);
    }
    if ((uint8_t)CALL_THIS(0x5664a0, ebp, 0x13)) ebx |= 0x400;
    if ((uint8_t)CALL_THIS(0x5664a0, ebp, 0x14)) ebx |= 0x100;

    GAME_VAR(uint32_t, 0xa54e54) = ebx;

    if ((uint8_t)CALL_THIS(0x566450, ebp, 0)) t8 = 2;
    {
        uint32_t s = t8;
        if ((uint8_t)CALL_THIS(0x566450, ebp, 1)) s |= 0x40;
        if ((uint8_t)CALL_THIS(0x566450, ebp, 2)) s |= 0x80;
        if ((uint8_t)CALL_THIS(0x566450, ebp, 3)) s |= 0x20;
        if ((uint8_t)CALL_THIS(0x566450, ebp, 4)) s |= 0x10;
        if ((uint8_t)CALL_THIS(0x566450, ebp, 5)) s |= 0x8;
        if ((uint8_t)CALL_THIS(0x566450, ebp, 6)) s |= 0x1;
        GAME_VAR(uint16_t, 0xa54e58) = (uint16_t)s;
    }
}
