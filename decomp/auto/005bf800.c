#include "../decomp.h"

/* assigns a string (result of 0x5bf590 on param) into global string at 0xa53760, sharing the buffer when possible */
GAME_FN(0x5bf800, CDECLCALL, void, sub_5bf800, (uint32_t param_1)) {
    uint32_t local[4];
    uint32_t *r;
    uint32_t esi, ebp;

    GAME_VAR(uint16_t, 0xa558b4) = 0;
    GAME_VAR(uint32_t, 0xa53770) = 0;
    r = (uint32_t *)CALL(sub_5bf590, (uint32_t)local, param_1);
    esi = GAME_VAR(uint32_t, 0x5da354);
    ebp = r[2];
    if (esi < ebp) ebp = esi;

    if ((uint32_t)r == 0xa53760) {
        uint32_t eax, ecx;
        if (GAME_VAR(uint32_t, 0xa53768) < ebp) {
            CALL(Xran_5c1d02);
        }
        CALL(Str_Unshare, 0xa53760);
        eax = GAME_VAR(uint32_t, 0xa53768);
        ecx = eax - ebp;
        if (!(ecx >= esi)) esi = ecx;
        if (esi != 0) {
            uint32_t edx = GAME_VAR(uint32_t, 0xa53764);
            uint32_t p = edx + ebp;
            uint32_t edi;
            CALL(memmove_5c38c0, p, p + esi, eax - esi - ebp);
            edi = GAME_VAR(uint32_t, 0xa53768) - esi;
            if (CALL(StrBuf_Reserve, 0xa53760, edi, 0) & 0xff) {
                CALL(sub_402960, 0xa53760, edi);
            }
        }
        CALL(String_Erase, 0xa53760, 0, 0);
    } else {
        int done = 0;
        if (ebp != 0 && ebp == r[2]) {
            uint32_t p = r[1];
            if (p == 0) p = 0x5da40c;
            if (*(uint8_t *)(p - 1) < 0xfe) {
                uint32_t q;
                CALL(RefString_Release, 0xa53760, 1);
                q = r[1];
                if (q == 0) q = 0x5da40c;
                GAME_VAR(uint32_t, 0xa53764) = q;
                GAME_VAR(uint32_t, 0xa53768) = r[2];
                GAME_VAR(uint32_t, 0xa5376c) = r[3];
                *(uint8_t *)(q - 1) = (uint8_t)(*(uint8_t *)(q - 1) + 1);
                done = 1;
            }
        }
        if (!done) {
            if (CALL(StrBuf_Reserve, 0xa53760, ebp, 1) & 0xff) {
                uint8_t *src = (uint8_t *)r[1];
                uint8_t *dst;
                uint32_t i;
                if (src == 0) src = (uint8_t *)0x5da40c;
                dst = (uint8_t *)GAME_VAR(uint32_t, 0xa53764);
                for (i = 0; i < ebp; i++) dst[i] = src[i];
                CALL(sub_402960, 0xa53760, ebp);
            }
        }
    }

    if (local[1] != 0) {
        uint8_t *cp = (uint8_t *)(local[1] - 1);
        uint8_t c = *cp;
        if (c != 0 && c != 0xff) {
            *cp = (uint8_t)(c - 1);
            GAME_VAR(uint8_t, 0xa53774) = 1;
            return;
        }
        CALL(sub_54a2d0, (uint32_t)cp);
    }
    GAME_VAR(uint8_t, 0xa53774) = 1;
}
