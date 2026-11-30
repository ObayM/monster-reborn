#include "../decomp.h"

/* mbstowcs-style internal: converts a multibyte string to wide chars (or counts the length when dest is NULL) */
GAME_FN(0x5c4d3b, CDECLCALL, uint32_t, sub_5c4d3b, (uint16_t *dest, const uint8_t *src, uint32_t count)) {
    uint32_t i = 0;
    uint32_t r;
    if (dest == NULL) {
        if (GAME_VAR(uint32_t, 0xa539dc) == 0) {
            return CALL_CDECL(0x5c6070, src);
        }
        r = CALL_STD(GAME_VAR(uint32_t, 0x5da1f4), GAME_VAR(uint32_t, 0xa539ec), 9, src, -1, 0, 0);
        if (r != 0) {
            return r - 1;
        }
    } else {
        if (count == 0) {
            return 0;
        }
        if (GAME_VAR(uint32_t, 0xa539dc) == 0) {
            do {
                *dest = (uint16_t)src[i];
                if (src[i] == 0) {
                    return i;
                }
                i++;
                dest++;
            } while (i < count);
            return i;
        }
        r = CALL_STD(GAME_VAR(uint32_t, 0x5da1f4), GAME_VAR(uint32_t, 0xa539ec), 9, src, -1, dest, count);
        if (r != 0) {
            return r - 1;
        }
        r = CALL_STD(GAME_VAR(uint32_t, 0x5da1b0));
        if (r == 0x7a) {
            const uint8_t *p = src;
            uint32_t counter = count - 1;
            for (;;) {
                uint8_t c = *p;
                uint32_t prev;
                if (c == 0) {
                    break;
                }
                if (GAME_VAR(uint8_t *, 0x5f0fe8)[(uint32_t)c * 2 + 1] & 0x80) {
                    p++;
                }
                prev = counter;
                p++;
                counter--;
                if (prev == 0) {
                    break;
                }
            }
            r = CALL_STD(GAME_VAR(uint32_t, 0x5da1f4), GAME_VAR(uint32_t, 0xa539ec), 1, src,
                         (uint32_t)((uintptr_t)p - (uintptr_t)src), dest, count);
            if (r != 0) {
                return r;
            }
        }
    }
    {
        uint32_t *e = (uint32_t *)CALL_CDECL(0x5c8513);
        *e = 0x2a;
    }
    return 0xffffffff;
}
