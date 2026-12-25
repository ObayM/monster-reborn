#include "../decomp.h"

/* string assign from another string (MSVC6 basic_string::assign(const string&) style, refcounted buffer) */
GAME_FN(0x4a5230, THISCALL, void, FileFinder_SetPattern, (uint32_t self, uint32_t other)) {
    uint32_t ebp = self + 4;
    uint32_t esi, ebx, eax;
    CALL(FileFinder_Close, self);
    esi = String_NoPosition;
    eax = FIELD(uint32_t, other, 8);
    ebx = eax;
    if (esi < ebx) ebx = esi;
    if (ebp == other) {
        if (FIELD(uint32_t, ebp, 8) < ebx) {
            CALL(String_ThrowOutOfRange);
        }
        CALL(Str_Unshare, ebp);
        eax = FIELD(uint32_t, ebp, 8) - ebx;
        if (eax < esi) esi = eax;
        if (esi != 0) {
            uint32_t ptr = FIELD(uint32_t, ebp, 4);
            uint32_t n = eax - esi;
            uint32_t dst = ebx + ptr;
            uint32_t edi;
            CALL(Mem_MoveBytes, dst, dst + esi, n);
            edi = FIELD(uint32_t, ebp, 8) - esi;
            if ((uint8_t)CALL(String_Reserve, ebp, edi, 0) != 0) {
                CALL(String_SetLength, ebp, edi);
            }
        }
        CALL(Str_Unshare, ebp);
        return;
    }
    if (ebx != 0 && ebx == eax) {
        uint32_t p = FIELD(uint32_t, other, 4);
        if (p == 0) p = ADDR(String_Empty);
        if (FIELD(uint8_t, p - 1, 0) < 0xfe) {
            uint32_t old = FIELD(uint32_t, ebp, 4);
            if (old != 0) {
                uint8_t c = FIELD(uint8_t, old - 1, 0);
                if (c == 0 || c == 0xff) {
                    CALL(Mem_Free, old - 1);
                } else {
                    FIELD(uint8_t, old - 1, 0) = (uint8_t)(c - 1);
                }
            }
            FIELD(uint32_t, ebp, 4) = 0;
            FIELD(uint32_t, ebp, 8) = 0;
            FIELD(uint32_t, ebp, 0xc) = 0;
            p = FIELD(uint32_t, other, 4);
            if (p == 0) p = ADDR(String_Empty);
            FIELD(uint32_t, ebp, 4) = p;
            FIELD(uint32_t, ebp, 8) = FIELD(uint32_t, other, 8);
            FIELD(uint32_t, ebp, 0xc) = FIELD(uint32_t, other, 0xc);
            FIELD(uint8_t, p - 1, 0) = (uint8_t)(FIELD(uint8_t, p - 1, 0) + 1);
            return;
        }
    }
    if ((uint8_t)CALL(String_Reserve, ebp, ebx, 1) != 0) {
        uint32_t src = FIELD(uint32_t, other, 4);
        uint32_t dst, i;
        if (src == 0) src = ADDR(String_Empty);
        dst = FIELD(uint32_t, ebp, 4);
        for (i = 0; i < ebx; i++) {
            FIELD(uint8_t, dst, i) = FIELD(uint8_t, src, i);
        }
        FIELD(uint32_t, ebp, 8) = ebx;
        FIELD(uint8_t, FIELD(uint32_t, ebp, 4), ebx) = 0;
    }
}
