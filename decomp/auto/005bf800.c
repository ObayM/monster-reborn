#include "../decomp.h"

GAME_FN(0x5bf800, CDECLCALL, void, Dialog_SetText, (uint32_t param_1)) {
    uint32_t local[4];
    uint32_t *r;
    uint32_t esi, ebp;

    Dialog_Answer = 0;
    Dialog_Kind = 0;
    r = (uint32_t *)CALL(Dialog_FormatText, (uint32_t)local, param_1);
    esi = String_NoPosition;
    ebp = r[2];
    if (esi < ebp) ebp = esi;

    if ((uint32_t)r == ADDR(Dialog_NextText)) {
        uint32_t eax, ecx;
        if (Dialog_NextTextLength < ebp) {
            CALL(String_ThrowOutOfRange);
        }
        CALL(Str_Unshare, ADDR(Dialog_NextText));
        eax = Dialog_NextTextLength;
        ecx = eax - ebp;
        if (!(ecx >= esi)) esi = ecx;
        if (esi != 0) {
            uint32_t edx = Dialog_NextTextStart;
            uint32_t p = edx + ebp;
            uint32_t edi;
            CALL(Mem_MoveBytes, p, p + esi, eax - esi - ebp);
            edi = Dialog_NextTextLength - esi;
            if (CALL(String_Reserve, ADDR(Dialog_NextText), edi, 0) & 0xff) {
                CALL(String_SetLength, ADDR(Dialog_NextText), edi);
            }
        }
        CALL(String_Erase, ADDR(Dialog_NextText), 0, 0);
    } else {
        int done = 0;
        if (ebp != 0 && ebp == r[2]) {
            uint32_t p = r[1];
            if (p == 0) p = ADDR(String_Empty);
            if (*(uint8_t *)(p - 1) < 0xfe) {
                uint32_t q;
                CALL(String_Tidy, ADDR(Dialog_NextText), 1);
                q = r[1];
                if (q == 0) q = ADDR(String_Empty);
                Dialog_NextTextStart = q;
                Dialog_NextTextLength = r[2];
                Dialog_NextTextRoom = r[3];
                *(uint8_t *)(q - 1) = (uint8_t)(*(uint8_t *)(q - 1) + 1);
                done = 1;
            }
        }
        if (!done) {
            if (CALL(String_Reserve, ADDR(Dialog_NextText), ebp, 1) & 0xff) {
                uint8_t *src = (uint8_t *)r[1];
                uint8_t *dst;
                uint32_t i;
                if (src == 0) src = (uint8_t *)ADDR(String_Empty);
                dst = (uint8_t *)Dialog_NextTextStart;
                for (i = 0; i < ebp; i++) dst[i] = src[i];
                CALL(String_SetLength, ADDR(Dialog_NextText), ebp);
            }
        }
    }

    if (local[1] != 0) {
        uint8_t *cp = (uint8_t *)(local[1] - 1);
        uint8_t c = *cp;
        if (c != 0 && c != 0xff) {
            *cp = (uint8_t)(c - 1);
            Dialog_IsWaiting = 1;
            return;
        }
        CALL(Mem_Free, (uint32_t)cp);
    }
    Dialog_IsWaiting = 1;
}
