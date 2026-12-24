#include "../decomp.h"

/* state machine step: shifts a queue of 8-byte entries, sends one, advances the state at 0xa5780e */
GAME_FN(0x5b9ca0, CDECLCALL, uint32_t, sub_5b9ca0, (void)) {
    uint16_t w;
    uint32_t st;

    if ((GAME_VAR(uint8_t, 0xa577fa) & 0x10) && (GAME_VAR(uint32_t, 0xa58260) & 0x80)) {
        guest_shift(4);   /* a jmp */
        return CALL_CDECL(0x5b9bf0);
    }
    w = GAME_VAR(uint16_t, 0xa5780e);
    st = (uint32_t)w >> 8;
    if (st == 0) {
        int i;
        uint32_t ecx, edx;
        uint8_t al;
        if (GAME_VAR(uint16_t, 0xa558a8) == 0) return 0;
        guest_shift(-4);
        CALL_CDECL(0x5bde10, 0xa550a0, 0xa550a8, 8);
        GAME_VAR(uint16_t, 0xa558a8) = (uint16_t)(GAME_VAR(uint16_t, 0xa558a8) - 1);
        i = 0;
        if (GAME_VAR(uint16_t, 0xa558a8) != 0) {
            uint32_t p = 0xa550a8;
            guest_shift(-4);
            do {
                CALL_CDECL(0x5bde10, p, p + 8, 8);
                i++;
                p += 8;
            } while (i < (int32_t)(GAME_VAR(uint32_t, 0xa558a8) & 0xffff));
            guest_shift(4);
        }
        guest_shift(4);
        edx = GAME_VAR(uint32_t, 0xa58260);
        ecx = GAME_VAR(uint32_t, 0xa558ac);
        al = GAME_VAR(uint8_t, 0xa577fa);
        edx |= 0x100;
        ecx |= 0x4000;
        GAME_VAR(uint32_t, 0xa58260) = edx;
        GAME_VAR(uint32_t, 0xa558ac) = ecx;
        if (al & 0x10) {
            CALL_CDECL(0x5bd090, 0xf041, 0xa550a0, 8);
            GAME_VAR(uint32_t, 0xa58260) = GAME_VAR(uint32_t, 0xa58260) & 0xfffffeffu;
        }
        {
            uint32_t d = GAME_VAR(uint16_t, 0xa5780e);
            uint32_t a = GAME_VAR(uint8_t, 0xa5780e);
            uint32_t c = GAME_VAR(uint32_t, 0xa558ac);
            d = (d & 0xff00) + 0x100;
            a &= 0xff;
            c &= 0xffffc000u;
            d ^= a;
            GAME_VAR(uint32_t, 0xa558ac) = c;
            GAME_VAR(uint16_t, 0xa5780e) = (uint16_t)d;
            w = (uint16_t)d;
        }
        st = 1;
    } else if (st != 1) {
        if (st != 2) return 0;
    }
    if (st != 2) {
        CALL_CDECL(0x5b9470);
        if (GAME_VAR(uint32_t, 0xa558ac) & 0x4000) return 1;
        {
            uint32_t a = GAME_VAR(uint16_t, 0xa5780e);
            uint32_t c = GAME_VAR(uint8_t, 0xa5780e);
            a = (a & 0xff00) + 0x100;
            a ^= (c & 0xff);
            GAME_VAR(uint16_t, 0xa5780e) = (uint16_t)a;
            w = (uint16_t)a;
        }
    }
    if ((GAME_VAR(uint32_t, 0xa58260) & 0x100) == 0) return 1;
    GAME_VAR(uint16_t, 0xa5780e) = (uint16_t)(w & 0xff);
    if (GAME_VAR(uint16_t, 0xa558a8) != 0) return 1;
    if ((GAME_VAR(uint32_t, 0xa54e5c) & 0x180) != 0x80) return 0;
    if (GAME_VAR(uint32_t, 0xa558ac) & 0x4000) return 0;
    CALL_CDECL(0x5bc580, 0);
    return 1;
}
