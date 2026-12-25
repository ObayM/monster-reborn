#include "../decomp.h"

/* Strips a trailing '/' or '\\' from the string member at this+0x14 after assigning it from the argument */
GAME_FN(0x4a5370, THISCALL, void, String_AssignTrimSlash, (uint32_t self, uint32_t str)) {
    uint32_t s = self + 0x14;
    uint32_t p, ebp, ebx, edi, saved, eax, ecx;
    uint8_t c;

    CALL(String_AssignSub, s, str, 0, GAME_VAR(uint32_t, String_NoPosition));
    if (FIELD(uint32_t, self, 0x1c) == 0) return;

    p = FIELD(uint32_t, s, 4);
    if (p != 0) {
        c = FIELD(uint8_t, p - 1, 0);
        if (c != 0 && c != 0xff) {
            CALL(StrBuf_Reserve, s, FIELD(uint32_t, s, 8), 0);
        }
    }
    p = FIELD(uint32_t, s, 4);
    if (p != 0) FIELD(uint8_t, p - 1, 0) = 0xff;

    ecx = FIELD(uint32_t, s, 4);
    if (ecx == 0) eax = 0;
    else eax = FIELD(uint32_t, s, 8) + ecx;
    ebp = eax - 1;
    c = FIELD(uint8_t, eax - 1, 0);
    if (c != 0x2f && c != 0x5c) return;

    p = FIELD(uint32_t, s, 4);
    if (p != 0) {
        c = FIELD(uint8_t, p - 1, 0);
        if (c != 0 && c != 0xff) {
            CALL(StrBuf_Reserve, s, FIELD(uint32_t, s, 8), 0);
        }
    }
    p = FIELD(uint32_t, s, 4);
    if (p != 0) FIELD(uint8_t, p - 1, 0) = 0xff;

    if (ebp != 0) ebp -= FIELD(uint32_t, s, 4);
    eax = FIELD(uint32_t, s, 8);
    ebx = 1;
    if (eax < ebp) {
        CALL(Xran_5c1d02);
    }
    edi = FIELD(uint32_t, s, 4);
    saved = edi;
    if (edi != 0) {
        c = FIELD(uint8_t, edi - 1, 0);
        if (c != 0 && c != 0xff) {
            uint32_t len = 0;
            CALL(RefString_Release, s, 1);
            while (FIELD(uint8_t, edi + len, 0) != 0) len++;
            CALL(String_AssignN, s, saved, len);
        }
    }

    eax = FIELD(uint32_t, s, 8);
    ecx = eax - ebp;
    if (ecx < 1) {
        ebx = ecx;
        if (ebx == 0) return;
    }

    ecx = FIELD(uint32_t, s, 4);
    CALL(memmove_5c38c0, ecx + ebp, ecx + ebx + ebp, eax - ebx - ebp);
    edi = FIELD(uint32_t, s, 8) - ebx;
    if ((CALL(StrBuf_Reserve, s, edi, 0) & 0xff) == 0) return;
    eax = FIELD(uint32_t, s, 4);
    FIELD(uint32_t, s, 8) = edi;
    FIELD(uint8_t, edi + eax, 0) = 0;
}
