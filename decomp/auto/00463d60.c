#include "../decomp.h"

/* Sets mode and resets/rebuilds the UI lists for each of the 3 or 4 pages, then runs a final per-page update. */
GAME_FN(0x463d60, THISCALL, void, sub_463d60, (char *b, int32_t mode, uint32_t flag8)) {
    int32_t local_18;
    int32_t local_14 = 4;
    uint32_t edi;
    const char *src = (const char *)0x5f23d4;

    local_18 = 0;
    FIELD(int32_t, b, 0x8ec) = mode;
    if (mode == 1) {
        uint32_t obj = CALL_CDECL(0x54a1d0, 0x3f8);
        uint32_t newp;
        if (obj != 0) {
            newp = CALL_THIS(0x476560, obj);
        } else {
            newp = 0;
        }
        {
            uint32_t vt = FIELD(uint32_t, b, 0xa58);
            uint32_t m = (uint32_t)(b + 0xa58);
            CALL_THIS(FIELD(uint32_t, (void *)vt, 4), m);
            if (newp != 0) {
                FIELD(uint32_t, b, 0xa5c) = newp;
                FIELD(uint32_t, b, 0xa64) = m;
                FIELD(uint32_t, b, 0xa60) = m;
            }
        }
        local_14 = 3;
    }
    GAME_VAR(uint32_t, 0x5f3398) = 0;
    GAME_VAR(uint8_t, 0x5f339c) = 0;
    CALL_THIS(0x4646d0, b);
    GAME_VAR(uint32_t, 0x5f33a0) = 0;
    FIELD(uint32_t, b, 0xbf4) = 0;
    FIELD(uint8_t, b, 0x208) = 0;
    local_18 = 0;
    if (local_14 > 0) {
        do {
            if ((uint32_t)local_18 > 3) goto dflt;
            if (local_18 == 0) {
                int32_t n = (int32_t)(GAME_VAR(uint32_t, 0xa54f3c) & 0xffff);
                uint32_t p = 0xa54e60;
                CALL_THIS(0x464810, b, 0, n);
                if (n > 0) {
                    do {
                        CALL_THIS(0x464930, b, (uint32_t)GAME_VAR(uint16_t, p), (uint32_t)&local_18, 1);
                        p += 2;
                        n--;
                    } while (n != 0);
                }
                CALL_THIS(0x4633d0, b, 0);
            } else if (local_18 == 1) {
                int32_t n = (int32_t)GAME_VAR(uint16_t, 0xa54f3e);
                uint32_t p = 0xa54f00;
                CALL_THIS(0x464810, b, 1, n);
                if (n > 0) {
                    do {
                        CALL_THIS(0x464930, b, (uint32_t)GAME_VAR(uint16_t, p), (uint32_t)&local_18, 1);
                        p += 2;
                        n--;
                    } while (n != 0);
                }
                CALL_THIS(0x4633d0, b, 1);
            } else if (local_18 == 2) {
                int32_t n = (int32_t)(GAME_VAR(uint32_t, 0xa54f40) & 0xffff);
                uint32_t p = 0xa54f1e;
                CALL_THIS(0x464810, b, 2, n);
                if (n > 0) {
                    do {
                        CALL_THIS(0x464930, b, (uint32_t)GAME_VAR(uint16_t, p), (uint32_t)&local_18, 1);
                        p += 2;
                        n--;
                    } while (n != 0);
                }
                CALL_THIS(0x4633d0, b, 2);
            } else {
                int32_t cnt = 0;
                uint32_t p = 0xa53cce;
                int32_t idx, i, k;
                do {
                    if (GAME_VAR(uint8_t, p) != 0) cnt++;
                    p += 2;
                } while ((int32_t)p < 0xa54582);
                CALL_THIS(0x464fc0, b, 3, cnt);
                idx = 1;
                p = 0xa53cce;
                do {
                    if (GAME_VAR(uint8_t, p) != 0) {
                        uint16_t a = (uint16_t)CALL_CDECL(0x4024e0, idx);
                        uint32_t c = CALL_CDECL(0x5bea60);
                        if ((uint16_t)(a & c) != 0) {
                            uint32_t w = GAME_VAR(uint16_t, p);
                            uint32_t v = (w & 0xff) - ((w >> 12) & 3) - ((w >> 10) & 3) - ((w >> 8) & 3);
                            CALL_THIS(0x464e20, b, local_18, idx, v);
                        }
                    }
                    p += 2;
                    idx++;
                } while ((int32_t)p < 0xa54582);
                if ((uint8_t)flag8 != 0) {
                    CALL_THIS(0x4655d0, b, local_18, 7, 1, 0);
                    CALL_THIS(0x466010, b, 3, 0xffffffff);
                    CALL_THIS(0x465610, b, 3, 1, 0, 0xffffffff, 0xffffffff, 0xffffffff, 0);
                }
                i = 0;
                k = 0;
                for (;;) {
                    int32_t esi = local_18;
                    uint32_t off = (uint32_t)(esi + 0xb) << 4;
                    char *o = b + off;
                    int32_t lim;
                    int32_t beg = FIELD(int32_t, o, 4);
                    if (beg != 0 && (int32_t)(((uint32_t)(FIELD(int32_t, o, 8) - beg)) & 0xfffffff0u) > 0xa0) {
                        lim = 10;
                    } else {
                        beg = FIELD(int32_t, o, 4);
                        if (beg == 0) lim = 0;
                        else lim = (FIELD(int32_t, o, 8) - beg) >> 4;
                    }
                    if (i >= lim) break;
                    {
                        uint32_t t = FIELD(uint32_t, b, (uint32_t)esi * 16 + 0xb4);
                        uint32_t u = FIELD(uint32_t, (void *)t, k + 4);
                        uint32_t first = FIELD(uint32_t, (void *)u, 0);
                        CALL_THIS(0x464930, b, first, (uint32_t)&local_18, 0);
                    }
                    i++;
                    k += 0x10;
                }
                i = 0;
                for (;;) {
                    uint32_t off = (uint32_t)(local_18 + 0xb) << 4;
                    char *o = b + off;
                    int32_t beg = FIELD(int32_t, o, 4);
                    int32_t sz, lim;
                    if (beg == 0) sz = 0;
                    else sz = (FIELD(int32_t, o, 8) - beg) >> 4;
                    if (10 - sz > 0) lim = 10 - sz;
                    else lim = 0;
                    if (i >= lim) break;
                    CALL_THIS(0x464930, b, 0, (uint32_t)&local_18, 0);
                    i++;
                }
                CALL_THIS(0x4667c0, b, local_18);
            }

            if (local_18 == 3) {
                uint32_t str = (uint32_t)(b + 0x94c);
                uint32_t len, cap;
                uint8_t *p;
                const char *s = src;
                FIELD(uint32_t, b, 0x960) = (uint32_t)(b + 0xe0);
                FIELD(uint32_t, b, 0x948) = 0;
                len = 0;
                while (s[len] != 0) len++;
                if (len > 0xfffffffdu) CALL_CDECL(0x5c1ad6);
                p = FIELD(uint8_t *, b, 0x950);
                if (p != 0 && p[-1] != 0 && p[-1] != 0xff) {
                    if (len == 0) {
                        p[-1] = (uint8_t)(p[-1] - 1);
                        CALL_THIS(0x402850, str, 0);
                        FIELD(uint32_t, b, 0x95c) = 1;
                        goto next;
                    }
                    goto a_realloc;
                }
                if (len == 0) {
                    CALL_THIS(0x402850, str, 1);
                    FIELD(uint32_t, b, 0x95c) = 1;
                    goto next;
                }
                cap = FIELD(uint32_t, b, 0x958);
                if (cap > 0x1f || cap < len) {
                    CALL_THIS(0x402850, str, 1);
                } else {
                    goto a_copy;
                }
            a_realloc:
                CALL_THIS(0x402aa0, str, len);
            a_copy:
                {
                    uint8_t *d = FIELD(uint8_t *, b, 0x950);
                    uint32_t j;
                    for (j = 0; j < len; j++) d[j] = (uint8_t)src[j];
                    d = FIELD(uint8_t *, b, 0x950);
                    FIELD(uint32_t, b, 0x954) = len;
                    d[len] = 0;
                    FIELD(uint32_t, b, 0x95c) = 1;
                }
            } else {
            dflt:
                {
                    char *sp = b + 0x8f4 + (uint32_t)local_18 * 28;
                    uint32_t str = (uint32_t)(sp + 4);
                    uint32_t len, cap;
                    uint8_t *p;
                    const char *s = src;
                    FIELD(uint32_t, sp, 0x18) = (uint32_t)(b + ((uint32_t)(local_18 + 2) << 4));
                    FIELD(uint32_t, sp, 0) = 0;
                    len = 0;
                    while (s[len] != 0) len++;
                    if (len > 0xfffffffdu) CALL_CDECL(0x5c1ad6);
                    p = FIELD(uint8_t *, sp, 8);
                    if (p != 0 && p[-1] != 0 && p[-1] != 0xff) {
                        if (len == 0) {
                            p[-1] = (uint8_t)(p[-1] - 1);
                            FIELD(uint32_t, sp, 8) = 0;
                            FIELD(uint32_t, sp, 0xc) = 0;
                            FIELD(uint32_t, sp, 0x10) = 0;
                            goto d_done;
                        }
                        goto d_realloc;
                    }
                    if (len == 0) {
                        CALL_THIS(0x402850, str, 1);
                        goto d_done;
                    }
                    cap = FIELD(uint32_t, sp, 0x10);
                    if (cap > 0x1f || cap < len) {
                        CALL_THIS(0x402850, str, 1);
                    } else {
                        goto d_copy;
                    }
                d_realloc:
                    CALL_THIS(0x402aa0, str, len);
                d_copy:
                    {
                        uint8_t *d = FIELD(uint8_t *, sp, 8);
                        uint32_t j;
                        for (j = 0; j < len; j++) d[j] = (uint8_t)src[j];
                        d = FIELD(uint8_t *, sp, 8);
                        FIELD(uint32_t, sp, 0xc) = len;
                        d[len] = 0;
                    }
                d_done:
                    FIELD(uint32_t, sp, 0x14) = 0;
                }
            }
        next:
            local_18 = local_18 + 1;
        } while (local_18 < local_14);
    }
    edi = 0;
    do {
        CALL_THIS(0x466290, b, edi, 1, 0);
        edi++;
    } while ((int32_t)edi < 3);
}
