#include "../decomp.h"

/* assigns a refcounted string buffer to *this, sharing the source buffer when possible */
GAME_FN(0x40fef0, THISCALL, void, String_AssignValue, (uint32_t *self, uint32_t a0, uint8_t *src, uint32_t len, uint32_t extra)) {
    uint32_t maxlen = String_NoPosition;
    uint32_t n = len;
    uint32_t cnt = maxlen;
    (void)a0;

    if (maxlen < n) n = maxlen;

    if ((uint32_t *)self == (uint32_t *)((uint8_t *)guest_frame() + 0x20)) {
        if (self[2] < n) {
            CALL(String_ThrowOutOfRange);
        }
        CALL(Str_Unshare, self);
        {
            uint32_t rem = self[2] - n;
            if (rem < cnt) cnt = rem;
            if (cnt != 0) {
                uint32_t base = n + self[1];
                uint32_t e;
                CALL(Mem_MoveBytes, base, cnt + base, rem - cnt);
                e = self[2] - cnt;
                if ((uint8_t)CALL(String_Reserve, self, e, 0) != 0) {
                    CALL(String_SetLength, self, e);
                }
            }
        }
        CALL(String_Erase, self, 0, 0);
    } else {
        int do_copy = 1;
        if (n != 0 && n == len) {
            uint8_t *p = src ? src : (uint8_t *)ADDR(String_Empty);
            if (p[-1] < 0xfe) {
                CALL(String_Tidy, self, 1);
                p = src ? src : (uint8_t *)ADDR(String_Empty);
                self[1] = (uint32_t)p;
                self[2] = len;
                self[3] = extra;
                p[-1]++;
                do_copy = 0;
            }
        }
        if (do_copy) {
            if ((uint8_t)CALL(String_Reserve, self, n, 1) != 0) {
                uint8_t *s = src;
                uint8_t *d;
                uint32_t i;
                if (s == 0) s = (uint8_t *)ADDR(String_Empty);
                d = (uint8_t *)self[1];
                for (i = n >> 2; i != 0; i--) {
                    *(uint32_t *)d = *(uint32_t *)s;
                    s += 4;
                    d += 4;
                }
                for (i = n & 3; i != 0; i--) {
                    *d++ = *s++;
                }
                CALL(String_SetLength, self, n);
            }
        }
    }

    if (src != 0) {
        uint8_t c = src[-1];
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, (uint32_t)(src - 1));
        } else {
            src[-1] = (uint8_t)(c - 1);
        }
    }
}
