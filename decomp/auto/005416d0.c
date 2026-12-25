#include "../decomp.h"

/* Strips the filename from a path string, leaving the directory part, or appends a backslash if there is none. */
GAME_FN(0x5416d0, CDECLCALL, uint32_t, Path_StripFileName, (uint8_t *self)) {
    uint8_t *selfp = self;
    uint8_t *buf = (uint8_t *)guest_frame() + 0x10;
    volatile uint32_t *prev_slot = (volatile uint32_t *)((uint8_t *)guest_frame() + 0x30);
    uint8_t *p;
    uint8_t *last;
    uint32_t flag;
    uint32_t r;
    uint8_t c;

    if (FIELD(uint32_t, selfp, 8) == 0) {
        return 1;
    }
    CALL(String_Freeze, selfp);
    p = FIELD(uint8_t *, selfp, 4);
    {
        uint32_t t = CALL(String_Substr, selfp, buf, 0, 2);
        const uint8_t *s = (const uint8_t *)STR(0x5eca48, "\\\\");
        uint32_t n = 0;
        while (s[n] != 0) n++;
        r = CALL(String_CompareSub, t, 0, FIELD(uint32_t, t, 8), STR(0x5eca48, "\\\\"), n);
    }
    CALL(String_Tidy, buf, 1);
    if (r == 0) {
        p += 2;
        if (*p == 0) {
            return 1;
        }
        flag = 0;
        while ((c = *p) != 0) {
            if (flag) {
                flag = 0;
                p++;
                continue;
            }
            if (GAME_VAR(uint8_t, ADDR(Codepage_LeadByteFlags) + c) & 4) {
                flag = 1;
                p++;
                continue;
            }
            flag = 0;
            if (c == 0x5c || c == 0x2f) {
                p++;
                break;
            }
            p++;
        }
    }

    last = NULL;
    *prev_slot = 0;
    flag = 0;
    while ((c = *p) != 0) {
        if (flag) {
            flag = 0;
            p++;
            continue;
        }
        if (GAME_VAR(uint8_t, ADDR(Codepage_LeadByteFlags) + c) & 4) {
            flag = 1;
            p++;
            continue;
        }
        flag = 0;
        if (c == 0x5c || c == 0x2f) {
            *prev_slot = (uint32_t)last;
            last = p;
        }
        p++;
    }

    if (flag || p[-1] == 0x5c || p[-1] == 0x2f) {
        uint32_t edi, ebx, len, avail;
        uint8_t *d;
        if (*prev_slot == 0) {
            return 1;
        }
        d = FIELD(uint8_t *, selfp, 4);
        if (d != NULL && d[-1] != 0 && d[-1] != 0xff) {
            CALL(String_Reserve, selfp, FIELD(uint32_t, selfp, 8), 0);
        }
        d = FIELD(uint8_t *, selfp, 4);
        if (d != NULL) {
            d[-1] = 0xff;
        }
        ebx = 0;
        d = FIELD(uint8_t *, selfp, 4);
        if (d != NULL) {
            ebx = (uint32_t)d + FIELD(uint32_t, selfp, 8);
        }
        p = (uint8_t *)(uintptr_t)(*prev_slot) + 1;
        CALL(String_Freeze, selfp);
        if (p == NULL) {
            edi = 0;
        } else {
            edi = (uint32_t)p - FIELD(uint32_t, selfp, 4);
        }
        if (ebx != 0) {
            ebx = ebx - (uint32_t)p;
        }
        if (FIELD(uint32_t, selfp, 8) < edi) {
            CALL(String_ThrowOutOfRange);
        }
        CALL(Str_Unshare, selfp);
        len = FIELD(uint32_t, selfp, 8);
        avail = len - edi;
        if (avail < ebx) {
            ebx = avail;
        }
        if (ebx != 0) {
            uint32_t base = FIELD(uint32_t, selfp, 4);
            CALL(Mem_MoveBytes, base + edi, base + ebx + edi, len - ebx - edi);
            edi = FIELD(uint32_t, selfp, 8) - ebx;
            if ((uint8_t)CALL(String_Reserve, selfp, edi, 0) != 0) {
                uint32_t dd = FIELD(uint32_t, selfp, 4);
                FIELD(uint32_t, selfp, 8) = edi;
                FIELD(uint8_t, dd, edi) = 0;
            }
        }
        return 0;
    } else if (last == NULL) {
        uint32_t len = FIELD(uint32_t, selfp, 8);
        uint32_t nl;
        if (String_NoPosition - len <= 1) {
            CALL(String_ThrowLengthError);
        }
        nl = FIELD(uint32_t, selfp, 8) + 1;
        if ((uint8_t)CALL(String_Reserve, selfp, nl, 0) != 0) {
            uint32_t cur = FIELD(uint32_t, selfp, 8);
            uint32_t base = FIELD(uint32_t, selfp, 4);
            FIELD(uint8_t, base, cur) = 0x5c;
            base = FIELD(uint32_t, selfp, 4);
            FIELD(uint32_t, selfp, 8) = nl;
            FIELD(uint8_t, base, nl) = 0;
        }
        return 0;
    } else {
        uint8_t *d;
        uint32_t ebx, pos;
        d = FIELD(uint8_t *, selfp, 4);
        if (d != NULL && d[-1] != 0 && d[-1] != 0xff) {
            CALL(String_Reserve, selfp, FIELD(uint32_t, selfp, 8), 0);
        }
        d = FIELD(uint8_t *, selfp, 4);
        if (d != NULL) {
            d[-1] = 0xff;
        }
        ebx = 0;
        d = FIELD(uint8_t *, selfp, 4);
        if (d != NULL) {
            ebx = (uint32_t)d + FIELD(uint32_t, selfp, 8);
        }
        last = last + 1;
        CALL(String_Freeze, selfp);
        if (last == NULL) {
            pos = 0;
        } else {
            pos = (uint32_t)last - FIELD(uint32_t, selfp, 4);
        }
        if (ebx == 0) {
            CALL(String_Erase, selfp, pos, 0);
        } else {
            CALL(String_Erase, selfp, pos, ebx - (uint32_t)last);
        }
        return 0;
    }
}
