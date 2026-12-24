#include "../decomp.h"

/* validates a field entry and drives the duel step/phase logic for the 0x7e and 0x80 modes */
GAME_FN(0x588b70, CDECLCALL, uint16_t, Duel_CheckAction_588b70, (uint8_t *self, uint32_t param_2)) {
    uint16_t v;
    uint32_t idx;
    uint32_t d;
    uint32_t mode;

    if (self[4] & 4)
        return 0;

    v = *(uint16_t *)(self + 2);
    idx = ((((uint32_t)v >> 1) & 0x1f) * 0x90) + (((uint32_t)v & 1) * 0xd44);
    d = *(uint32_t *)(0xa55d74 + idx) & 0xfff;
    if ((uint16_t)d != *(uint16_t *)self)
        return 0;

    if (GAME_VAR(uint8_t, 0xa577ec) & 1)
        return 0;

    if (*(uint16_t *)(self + 6) == 0)
        return 0;

    mode = GAME_VAR(uint8_t, 0xa55c8a);
    if (mode == 0x7e)
        goto mode_7e;
    if (mode == 0x80) {
        if (CALL_CDECL(0x580870, (uint32_t)(uintptr_t)self, param_2, 0) != 2)
            return 0;
        CALL_CDECL(0x5bf800, 0x27);
        GAME_VAR(uint16_t, 0xa57804) &= 0xfffc;
        GAME_VAR(uint16_t, 0xa57808) &= 0xff00;
        return 0x7e;
    }
    return 0;

mode_7e:
    if (GAME_VAR(uint8_t, 0xa57804) & 2)
        goto step_59df40;

    if (CALL_CDECL(0x5beed0) == 0) {
        uint32_t a = GAME_VAR(uint32_t, 0xa54e54);
        GAME_VAR(uint16_t, 0xa57804) &= 0xfffe;
        if (a & 0x102) {
            CALL_CDECL(0x5bf4b0);
            return 0x80;
        }
    } else {
        if (CALL_CDECL(0x5b88d0) != 0 || (GAME_VAR(uint8_t, 0xa57804) & 1) == 0) {
            CALL_CDECL(0x5bf4b0);
            GAME_VAR(uint16_t, 0xa57808) &= 0xff00;
            if (GAME_VAR(uint32_t, 0xa55044) == (uint32_t)(self[2] & 1) &&
                GAME_VAR(uint32_t, 0xa55048) == 0xb) {
                uint32_t r = CALL_CDECL(0x5beeb0);
                uint32_t res = CALL_CDECL(0x5aab90, (uint32_t)(self[2] & 1), r);
                uint32_t cl;
                GAME_VAR(uint16_t, 0xa57806) = (uint16_t)res;
                cl = (((uint16_t)res != 0) ? 1u : 0u) ^ (uint32_t)(GAME_VAR(uint16_t, 0xa57804) & 0xff);
                cl &= 1;
                GAME_VAR(uint16_t, 0xa57804) ^= (uint16_t)cl;
            }
        }
        CALL_CDECL(0x5b88a0);
    }

    if (GAME_VAR(uint8_t, 0xa57804) & 1) {
        CALL_CDECL(0x5b8910);
    } else {
        GAME_VAR(uint16_t, 0xa57808) &= 0xff00;
        CALL_CDECL(0x5bf4b0);
    }
    if ((GAME_VAR(uint8_t, 0xa57804) & 2) == 0)
        return 0x7e;

step_59df40:
    {
        uint32_t m = GAME_VAR(uint8_t, 0xa57804) & 0x78;
        uint32_t arg = (m == 0) ? 1u : 0u;
        if (CALL_CDECL(0x59df40, arg, 0, 0) != 0)
            return 0;
        if ((GAME_VAR(uint8_t, 0xa57804) & 2) == 0)
            GAME_VAR(uint16_t, 0xa57804) &= 0xfffe;
    }
    return 0x7e;
}
