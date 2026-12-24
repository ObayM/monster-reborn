#include "../decomp.h"

/* Updates timing fields and input bitmask globals from the input objects */
GAME_FN(0x5beee0, CDECLCALL, void, Input_UpdateState_5beee0, (void)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t objptr = GAME_VAR(uint32_t, 0xa53754);
    uint32_t base = GAME_VAR(uint32_t, 0x5f2fb8);
    uint32_t esi_obj = base + 0x248;
    uint32_t ebp_obj = base + 0x410;
    uint32_t edi = GAME_VAR(uint32_t, 0x5f2fdc);
    uint32_t ebx = 0;

    *(volatile uint32_t *)(frame + 0x1c) = objptr;
    *(volatile uint8_t *)(frame + 0x12) = 0;
    *(volatile uint8_t *)(frame + 0x13) = 0;
    *(volatile uint32_t *)(frame + 0x14) = 0;
    *(volatile uint32_t *)(frame + 0x18) = 0;

    {
        uint32_t vtbl = *(volatile uint32_t *)esi_obj;
        uint32_t fn = *(volatile uint32_t *)(vtbl + 0x14);
        CALL_THIS(fn, esi_obj, (uint32_t)(frame + 0x12), (uint32_t)(frame + 0x13));
    }

    if (edi != 0) {
        uint32_t retp = CALL_THIS(0x418b50, edi, (uint32_t)(frame + 0x14));
        uint16_t w = *(volatile uint16_t *)retp;
        uint32_t v;
        *(volatile uint16_t *)(frame + 0x14) = w;
        v = *(volatile uint32_t *)(frame + 0x14) & 0xffffu;
        GAME_VAR(uint32_t, 0xa55044) = v & 1u;
        GAME_VAR(uint32_t, 0xa5504c) = (v >> 6) & 0xffu;
        GAME_VAR(uint32_t, 0xa55048) = (v >> 1) & 0x1fu;
        ((volatile uint8_t *)objptr)[4] = 1;
    } else {
        uint32_t vtbl = *(volatile uint32_t *)esi_obj;
        uint32_t fn = *(volatile uint32_t *)(vtbl + 4);
        uint32_t a24, a20, r;
        CALL_THIS(fn, esi_obj, (uint32_t)(frame + 0x24), (uint32_t)(frame + 0x20));
        a24 = *(volatile uint32_t *)(frame + 0x24);
        a20 = *(volatile uint32_t *)(frame + 0x20);
        r = CALL_CDECL(0x45c3f0, a24, a20);
        if ((int32_t)r >= 0) {
            uint32_t bl;
            uint16_t bx;
            GAME_VAR(uint32_t, 0xa55044) = r & 0xffu;
            bx = (uint16_t)r;
            bx >>= 8;
            bl = (uint32_t)(bx & 0xffu);
            if (bl < 10u) {
                GAME_VAR(uint32_t, 0xa55048) = (bl / 5u) * 5u;
                GAME_VAR(uint32_t, 0xa5504c) = bl % 5u;
            } else {
                GAME_VAR(uint32_t, 0xa55048) = bl;
                GAME_VAR(uint32_t, 0xa5504c) = 0;
            }
            ebx = *(volatile uint32_t *)(frame + 0x14);
        }
        ((volatile uint8_t *)objptr)[4] = 0;
    }

    if (*(volatile uint8_t *)(frame + 0x12) != 0) {
        *(volatile uint32_t *)(frame + 0x14) = 0x200;
        ebx = *(volatile uint32_t *)(frame + 0x14);
    }

    {
        uint32_t vtbl = *(volatile uint32_t *)esi_obj;
        uint32_t fn = *(volatile uint32_t *)(vtbl + 0x34);
        if ((uint8_t)CALL_THIS(fn, esi_obj) != 0)
            ebx |= 0x100u;
    }

    if ((uint8_t)CALL_THIS(0x5664a0, ebp_obj, 0)) ebx |= 0x2u;
    if ((uint8_t)CALL_THIS(0x5664a0, ebp_obj, 1)) ebx |= 0x40u;
    if ((uint8_t)CALL_THIS(0x5664a0, ebp_obj, 2)) ebx |= 0x80u;
    if ((uint8_t)CALL_THIS(0x5664a0, ebp_obj, 3)) ebx |= 0x20u;
    if ((uint8_t)CALL_THIS(0x5664a0, ebp_obj, 4)) ebx |= 0x10u;
    if ((uint8_t)CALL_THIS(0x5664a0, ebp_obj, 5)) ebx |= 0x8u;
    if ((uint8_t)CALL_THIS(0x5664a0, ebp_obj, 6)) ebx |= 0x1u;

    {
        int32_t i;
        for (i = 0; i < 0xc; i++) {
            if ((uint8_t)CALL_THIS(0x5664a0, ebp_obj, i + 7))
                ebx |= 0x10000u << (i & 31);
        }
    }
    if ((uint8_t)CALL_THIS(0x5664a0, ebp_obj, 0x13)) ebx |= 0x400u;
    if ((uint8_t)CALL_THIS(0x5664a0, ebp_obj, 0x14)) ebx |= 0x100u;

    GAME_VAR(uint32_t, 0xa54e54) = ebx;

    if ((uint8_t)CALL_THIS(0x566450, ebp_obj, 0)) {
        *(volatile uint32_t *)(frame + 0x18) = 2;
    }
    {
        uint32_t s;
        uint8_t al1 = (uint8_t)CALL_THIS(0x566450, ebp_obj, 1);
        s = *(volatile uint32_t *)(frame + 0x18);
        if (al1) s |= 0x40u;
        if ((uint8_t)CALL_THIS(0x566450, ebp_obj, 2)) s |= 0x80u;
        if ((uint8_t)CALL_THIS(0x566450, ebp_obj, 3)) s |= 0x20u;
        if ((uint8_t)CALL_THIS(0x566450, ebp_obj, 4)) s |= 0x10u;
        if ((uint8_t)CALL_THIS(0x566450, ebp_obj, 5)) s |= 0x8u;
        if ((uint8_t)CALL_THIS(0x566450, ebp_obj, 6)) s |= 0x1u;
        GAME_VAR(uint16_t, 0xa54e58) = (uint16_t)s;
    }
}
