#include "../decomp.h"

/* WideCharToMultiByte-style CRT conversion used by the game */
GAME_FN(0x5c448a, CDECLCALL, uint32_t, WcsToMbs_5c448a, (char *dest, const uint16_t *src, uint32_t count)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    volatile uint32_t *flag = (volatile uint32_t *)(frame + 0x10);
    volatile uint32_t *kslot = (volatile uint32_t *)(frame + 0x0c);
    volatile uint32_t *srcslot = (volatile uint32_t *)(frame + 0x24);
    volatile uint32_t *countslot = (volatile uint32_t *)(frame + 0x28);
    volatile uint8_t *tmp = (volatile uint8_t *)(frame + 0x16);
    char *d = dest;
    const uint16_t *s = src;
    uint32_t cnt = count;
    uint32_t n = 0;
    uint32_t r;
    int32_t k;
    int32_t j;

    *flag = 0;

    if (d == NULL) {
        if (GAME_VAR(uint32_t, 0xa539dc) == 0) {
            return CALL_CDECL(0x5c360e, (uint32_t)(uintptr_t)s);
        }
        r = CALL_STD(GAME_VAR(uint32_t, 0x5da1f0), GAME_VAR(uint32_t, 0xa539ec), 0x220,
                     (uint32_t)(uintptr_t)s, 0xffffffffu, 0, 0, 0,
                     (uint32_t)(uintptr_t)flag);
        if (r != 0 && *flag == 0) {
            return r - 1;
        }
        goto fail;
    }

    if (cnt == 0) {
        return 0;
    }

    if (GAME_VAR(uint32_t, 0xa539dc) == 0) {
        while (*s <= 0xff) {
            uint16_t w;
            d[n] = (char)*s;
            w = *s;
            s++;
            if (w == 0) {
                return n;
            }
            n++;
            if (!(n < cnt)) {
                return n;
            }
        }
        goto fail;
    }

    if (GAME_VAR(uint32_t, 0x5f11f4) == 1) {
        uint32_t len = CALL_CDECL(0x5c4639, (uint32_t)(uintptr_t)s, cnt);
        *countslot = len;
        r = CALL_STD(GAME_VAR(uint32_t, 0x5da1f0), GAME_VAR(uint32_t, 0xa539ec), 0x220,
                     (uint32_t)(uintptr_t)s, len, (uint32_t)(uintptr_t)d, len, 0,
                     (uint32_t)(uintptr_t)flag);
        if (r == 0 || *flag != 0) {
            goto fail;
        }
        if (d[r - 1] != 0) {
            return r;
        }
        return r - 1;
    }

    r = CALL_STD(GAME_VAR(uint32_t, 0x5da1f0), GAME_VAR(uint32_t, 0xa539ec), 0x220,
                 (uint32_t)(uintptr_t)s, 0xffffffffu, (uint32_t)(uintptr_t)d, cnt, 0,
                 (uint32_t)(uintptr_t)flag);
    if (r != 0) {
        if (*flag != 0) {
            goto fail;
        }
        return r - 1;
    }
    if (*flag != 0) {
        goto fail;
    }
    if (CALL_STD(GAME_VAR(uint32_t, 0x5da1b0)) != 0x7a) {
        goto fail;
    }

    for (;;) {
        if (n >= cnt) {
            return n;
        }
        k = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da1f0), GAME_VAR(uint32_t, 0xa539ec), 0,
                              (uint32_t)(uintptr_t)s, 1, (uint32_t)(uintptr_t)tmp,
                              GAME_VAR(uint32_t, 0x5f11f4), 0, (uint32_t)(uintptr_t)flag);
        *kslot = (uint32_t)k;
        if (k == 0 || *flag != 0) {
            goto fail;
        }
        if ((uint32_t)k + n > cnt) {
            return n;
        }
        for (j = 0; j < k; j++) {
            uint8_t c = tmp[j];
            d[n] = (char)c;
            if (c == 0) {
                return n;
            }
            n++;
        }
        *srcslot = *srcslot + 2;
        s = (const uint16_t *)(uintptr_t)(*srcslot);
    }

fail:
    *(uint32_t *)(uintptr_t)CALL_CDECL(0x5c8513) = 0x2a;
    return 0xffffffffu;
}
