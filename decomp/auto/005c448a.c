#include "../decomp.h"

/* wcstombs-style CRT routine: converts a wide string to a multibyte buffer (or returns the needed length when dest is NULL) */
GAME_FN(0x5c448a, CDECLCALL, uint32_t, WcsToMbs_5c448a, (char *dest, const uint16_t *src, uint32_t count)) {
    uint32_t bad = 0;
    uint32_t n = 0;
    uint32_t r;
    char tmp[2];

    if (dest == NULL) {
        if (GAME_VAR(uint32_t, 0xa539dc) == 0) {
            return CALL_CDECL(0x5c360e, src);
        }
        r = CALL_STD(GAME_VAR(uint32_t, 0x5da1f0), GAME_VAR(uint32_t, 0xa539ec), 0x220, src, -1, 0, 0, 0, (uint32_t)(uintptr_t)&bad);
        if (r != 0 && bad == 0) {
            return r - 1;
        }
        goto fail;
    }
    if (count == 0) {
        return 0;
    }
    if (GAME_VAR(uint32_t, 0xa539dc) == 0) {
        while (*src <= 0xff) {
            uint16_t w;
            dest[n] = (char)*src;
            w = *src;
            src++;
            if (w == 0) {
                return n;
            }
            n++;
            if (!(n < count)) {
                return n;
            }
        }
        goto fail;
    }
    if (GAME_VAR(uint32_t, 0x5f11f4) == 1) {
        uint32_t len = count;
        len = CALL_CDECL(0x5c4639, src, count);
        r = CALL_STD(GAME_VAR(uint32_t, 0x5da1f0), GAME_VAR(uint32_t, 0xa539ec), 0x220, src, len, dest, len, 0, (uint32_t)(uintptr_t)&bad);
        if (r == 0 || bad != 0) {
            goto fail;
        }
        if (dest[r - 1] != 0) {
            return r;
        }
        return r - 1;
    }
    r = CALL_STD(GAME_VAR(uint32_t, 0x5da1f0), GAME_VAR(uint32_t, 0xa539ec), 0x220, src, -1, dest, count, 0, (uint32_t)(uintptr_t)&bad);
    if (r != 0) {
        if (bad != 0) {
            goto fail;
        }
        return r - 1;
    }
    if (bad != 0) {
        goto fail;
    }
    if (CALL_STD(GAME_VAR(uint32_t, 0x5da1b0)) != 0x7a) {
        goto fail;
    }
    n = r;
    for (;;) {
        int32_t k, j;
        if (n >= count) {
            return n;
        }
        k = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1f0), GAME_VAR(uint32_t, 0xa539ec), 0, src, 1, (uint32_t)(uintptr_t)tmp, GAME_VAR(uint32_t, 0x5f11f4), 0, (uint32_t)(uintptr_t)&bad);
        if (k == 0 || bad != 0) {
            goto fail;
        }
        if ((uint32_t)k + n > count) {
            return n;
        }
        for (j = 0; j < k; j++) {
            char c = tmp[j];
            dest[n] = c;
            if (c == 0) {
                return n;
            }
            n++;
        }
        src++;
    }
fail:
    *(uint32_t *)CALL_CDECL(0x5c8513) = 0x2a;
    return 0xffffffff;
}
