#include "../decomp.h"

/* creates an HKLM registry key from string-derived subkey components, releasing refcounted temp buffers */
static void release_buf_481ff0(uint32_t p) {
    uint8_t *q = (uint8_t *)p;
    uint8_t al = *(q - 1);
    if (al == 0 || al == 0xff) {
        CALL_CDECL(0x54a2d0, (uint32_t)(q - 1));
    } else {
        *(q - 1) = (uint8_t)(al - 1);
    }
}

static void copy_fwd_481ff0(uint8_t *dst, const uint8_t *src, uint32_t n) {
    while (n != 0) {
        *dst++ = *src++;
        n--;
    }
}

GAME_FN(0x481ff0, THISCALL, int32_t, RegCreateKey_481ff0,
        (uint8_t *self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5)) {
    uint8_t *fr = (uint8_t *)guest_frame();
    uint8_t *B = fr + 0x1c;
    uint8_t al = *self;
    uint8_t *sel;
    uint32_t status;

    (void)arg1;
    (void)arg4;

    *(uint32_t *)(fr + 0x10) = 0xc;
    *(uint32_t *)(fr + 0x14) = 0;
    *(uint32_t *)(fr + 0x18) = 1;
    *B = al;

    CALL_THIS(0x402850, B, 0);
    CALL_THIS(0x403f40, B, (uint32_t)self, 0, GAME_VAR(uint32_t, 0x5da354));

    sel = (arg2 != 0) ? (uint8_t *)arg2 : (uint8_t *)0x5da40c;
    if (*sel != 0) {
        const uint8_t *lit = (const uint8_t *)0x5ec648;
        uint32_t len = 0;
        while (lit[len] != 0) len++;

        {
            uint32_t cap = GAME_VAR(uint32_t, 0x5da354);
            uint32_t cur = *(uint32_t *)(fr + 0x24);
            if ((uint32_t)(cap - cur) <= len) {
                CALL_CDECL(0x5c1ad6);
            }
        }
        if (len != 0) {
            uint32_t cur = *(uint32_t *)(fr + 0x24);
            uint32_t newlen = cur + len;
            if ((CALL_THIS(0x402980, B, newlen, 0) & 0xff) != 0) {
                uint32_t cur2 = *(uint32_t *)(fr + 0x24);
                uint8_t *data = *(uint8_t **)(fr + 0x20);
                copy_fwd_481ff0(data + cur2, lit, len);
                data = *(uint8_t **)(fr + 0x20);
                *(uint32_t *)(fr + 0x24) = newlen;
                data[newlen] = 0;
            }
        }

        {
            uint32_t dat = GAME_VAR(uint32_t, 0x5da354);
            uint32_t cnt = dat;
            if (arg3 < dat) cnt = arg3;
            {
                uint32_t cur = *(uint32_t *)(fr + 0x24);
                if ((uint32_t)(dat - cur) <= cnt) {
                    CALL_CDECL(0x5c1ad6);
                }
            }
            if (cnt != 0) {
                uint32_t cur = *(uint32_t *)(fr + 0x24);
                uint32_t newlen = cur + cnt;
                if ((CALL_THIS(0x402980, B, newlen, 0) & 0xff) != 0) {
                    uint32_t cur2 = *(uint32_t *)(fr + 0x24);
                    uint8_t *data = *(uint8_t **)(fr + 0x20);
                    const uint8_t *src = (arg2 != 0) ? (const uint8_t *)arg2 : (const uint8_t *)0x5da40c;
                    copy_fwd_481ff0(data + cur2, src, cnt);
                    CALL_THIS(0x402960, B, newlen);
                }
            }
        }
    }

    {
        uint32_t data = *(uint32_t *)(fr + 0x20);
        uint32_t key = (data != 0) ? data : 0x5da40c;
        status = CALL_STD(GAME_VAR(uint32_t, 0x5da008),
                          0x80000002u, key, 0u, 0u, 0u, 0xf003fu,
                          (uint32_t)(fr + 0x10), arg5, (uint32_t)(fr + 0x0c));
    }

    {
        uint32_t p = *(uint32_t *)(fr + 0x20);
        if (p != 0) release_buf_481ff0(p);
    }
    *(uint32_t *)(fr + 0x20) = 0;
    *(uint32_t *)(fr + 0x24) = 0;
    *(uint32_t *)(fr + 0x28) = 0;

    if (arg2 != 0) release_buf_481ff0(arg2);

    return (int32_t)status;
}
