#include "../pictures.h"

static int32_t Sar32(int32_t v, unsigned n) {
    uint32_t u = (uint32_t)v;
    n &= 31u;
    if (n == 0u) return v;
    if (v < 0) u = (u >> n) | (0xffffffffu << (32u - n));
    else u >>= n;
    return (int32_t)u;
}

static int32_t Div128(int32_t v) {
    uint32_t u = (uint32_t)v;
    if (v < 0) u += 0x7fu;
    return Sar32((int32_t)u, 7);
}

static int32_t Vec_CountCap10(uint32_t objAddr) {
    uint32_t begin = FIELD(uint32_t, (void *)objAddr, 0xe4);
    if (begin == 0) return 0;
    uint32_t end = FIELD(uint32_t, (void *)objAddr, 0xe8);
    uint32_t diff = end - begin;
    int32_t masked = (int32_t)(diff & 0xfffffff0u);
    if (masked > 0xa0) return 10;
    return Sar32((int32_t)diff, 4);
}

static int32_t Vec_Count(uint32_t objAddr) {
    uint32_t begin = FIELD(uint32_t, (void *)objAddr, 0xe4);
    if (begin == 0) return 0;
    uint32_t end = FIELD(uint32_t, (void *)objAddr, 0xe8);
    return Sar32((int32_t)(end - begin), 4);
}

/* per-frame update of board/UI state */
GAME_FN(0x46cee0, THISCALL, void, Board_Update_46cee0, (uint8_t *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    if (GAME_VAR(uint8_t, 0x005f3394) == 0) {
        uint32_t p3390 = GAME_VAR(uint32_t, 0x005f3390);
        if (FIELD(uint32_t, (void *)p3390, 0x1ac) == 0) {
            uint32_t p337c = GAME_VAR(uint32_t, 0x005f337c);
            uint32_t start = FIELD(uint32_t, (void *)p337c, 0x14);
            int enable = 0;
            if (start == 0) {
                enable = 1;
            } else {
                uint32_t end = FIELD(uint32_t, (void *)p337c, 0x18);
                if (((end - start) & 0xfffffff0u) == 0) enable = 1;
            }

            if (!enable) {
                int32_t i;
                for (i = 0; i < 8; i++) {
                    FIELD(uint8_t, self, 0x2ef + i * 0xc8) = 0;
                }
                FIELD(uint8_t, self, 0x3ce1) = 0;
                return;
            }

            {
                int32_t i;
                for (i = 0; i < 8; i++) {
                    FIELD(uint8_t, self, 0x2ef + i * 0xc8) = 1;
                }
            }
            FIELD(uint8_t, self, 0x3ce1) = 1;

            if (FIELD(uint8_t, self, 0x868) != 0) {
                CALL_THIS(0x46cea0, self);
            }

            if (FIELD(uint8_t, self, 0x2f0) != 0) {
                CALL_THIS(0x46cab0, self, 0xffffffffu, 1u);
                GAME_VAR(uint8_t, 0x005f33ad) = 1;
                GAME_VAR(uint8_t, 0x005f33ae) = 1;
                CALL_CDECL(0x5c03d0, 0x10000001u, 0u);
            }
            if (FIELD(uint8_t, self, 0x3b8) != 0) {
                CALL_THIS(0x46cab0, self, 0u, 1u);
                CALL_CDECL(0x5c03d0, 0x10000001u, 0u);
            }
            if (FIELD(uint8_t, self, 0x480) != 0) {
                CALL_THIS(0x46cab0, self, 1u, 1u);
                CALL_CDECL(0x5c03d0, 0x10000001u, 0u);
            }
            if (FIELD(uint8_t, self, 0x548) != 0) {
                CALL_THIS(0x46cab0, self, 2u, 1u);
                CALL_CDECL(0x5c03d0, 0x10000001u, 0u);
            }
            if (FIELD(uint8_t, self, 0x610) != 0) {
                CALL_THIS(0x46cab0, self, 7u, 1u);
                CALL_CDECL(0x5c03d0, 0x10000001u, 0u);
            }
            if (FIELD(uint8_t, self, 0x6d8) != 0) {
                CALL_THIS(0x46cab0, self, 8u, 1u);
                CALL_CDECL(0x5c03d0, 0x10000001u, 0u);
            }
            if (FIELD(uint8_t, self, 0x7a0) != 0) {
                CALL_THIS(0x46cab0, self, 3u, 1u);
                CALL_CDECL(0x5c03d0, 0x10000001u, 0u);
            }
            if (FIELD(uint8_t, self, 0x3ccc) != 0 &&
                FIELD(uint8_t, self, 0x3ccf) != 0) {
                CALL_THIS(0x46cab0, self, FIELD(uint32_t, self, 0x114), 1u);
                CALL_CDECL(0x5c03d0, 0x10000001u, 0u);
            }
        }
    }

    {
        int32_t mode = FIELD(int32_t, self, 0x100);
        if (mode == 1) {
            int32_t v = FIELD(int32_t, self, 0x104) + 0x19;
            FIELD(int32_t, self, 0x104) = v;
            if (v >= 0x100) {
                FIELD(int32_t, self, 0x100) = 0;
                FIELD(int32_t, self, 0x104) = 0x100;
            }
        } else if (mode == 2) {
            int32_t v = FIELD(int32_t, self, 0x104) - 0x19;
            FIELD(int32_t, self, 0x104) = v;
            if (v <= 0) {
                FIELD(int32_t, self, 0x100) = 0;
                FIELD(int32_t, self, 0x104) = 0;
            }
        }
    }

    {
        int32_t c = FIELD(int32_t, self, 0x104);
        int32_t cmin = (c < 0x80) ? c : 0x80;
        int32_t prod = (int32_t)(0u - 100u * (uint32_t)cmin);
        GAME_VAR(int32_t, 0x005f33a8) = Div128(prod);
    }

    {
        int32_t c = FIELD(int32_t, self, 0x104);
        int32_t cmin = (c < 0x80) ? c : 0x80;
        int32_t scaled = Div128((int32_t)(100u * (uint32_t)cmin));
        uint32_t arg1 = GAME_VAR(uint32_t, 0x005db6d8) - (uint32_t)scaled + 0x64u;
        uint32_t arg2 = GAME_VAR(uint32_t, 0x005db6dc);
        uint32_t vt = FIELD(uint32_t, self, 0x7a4);
        uint32_t fn = FIELD(uint32_t, (void *)vt, 0x10);
        CALL_THIS(fn, (void *)(self + 0x7a4), arg1, arg2);
    }

    {
        int32_t i;
        for (i = 0; i < 7; i++) {
            int32_t c = FIELD(int32_t, self, 0x104);
            int32_t excess = c - 0x80;
            int32_t cmin;
            int32_t sy;
            int32_t sx;
            uint32_t coordAddr = 0x005db6a0u + (uint32_t)i * 8u;
            uint32_t vt;
            uint32_t fn;

            if (excess <= 0) excess = 0;
            cmin = (c < 0x80) ? c : 0x80;

            sy = FIELD(int32_t, (void *)coordAddr, 4)
               + Div128((int32_t)(40u * (uint32_t)excess)) - 0x28;
            sx = FIELD(int32_t, (void *)coordAddr, 0)
               - Div128((int32_t)(100u * (uint32_t)cmin)) + 0x64;

            vt = FIELD(uint32_t, self, 0x22c + i * 0xc8);
            fn = FIELD(uint32_t, (void *)vt, 0x10);
            CALL_THIS(fn, (void *)(self + 0x22c + i * 0xc8), (uint32_t)sx, (uint32_t)sy);
        }
    }

    {
        int32_t c = FIELD(int32_t, self, 0x104);
        int32_t excess = c - 0x80;
        int32_t cmin;

        if (excess <= 0) excess = 0;
        cmin = (c < 0x80) ? c : 0x80;

        FIELD(int32_t, self, 0x3cac) =
            (int32_t)(0x342u - (uint32_t)Div128((int32_t)(100u * (uint32_t)cmin)));
        FIELD(int32_t, self, 0x3cb0) =
            Div128((int32_t)(40u * (uint32_t)excess)) - 0x1f;
    }

    {
        int32_t c = FIELD(int32_t, self, 0x104);
        int32_t excess = c - 0x80;
        int32_t cmin;

        if (excess <= 0) excess = 0;
        cmin = (c < 0x80) ? c : 0x80;

        FIELD(int32_t, self, 0x3bd4) =
            (int32_t)(0x2ddu - (uint32_t)Div128((int32_t)(100u * (uint32_t)cmin)));
        FIELD(int32_t, self, 0x3bd8) =
            Div128((int32_t)(40u * (uint32_t)excess)) - 0x1b;
    }

    {
        uint32_t gobj = GAME_VAR(uint32_t, 0x005f33e0);
        uint32_t vt = FIELD(uint32_t, (void *)gobj, 0);
        uint32_t fn = FIELD(uint32_t, (void *)vt, 4);
        CALL_THIS(fn, (void *)gobj, (void *)(frame + 0x24), (void *)(frame + 0x20));
    }

    {
        int32_t c = FIELD(int32_t, self, 0x104);
        int32_t cmin = (c < 0x80) ? c : 0x80;
        int32_t base = 100 - Div128((int32_t)(100u * (uint32_t)cmin));
        int32_t xout = FIELD(int32_t, frame, 0x20);
        int32_t yout = FIELD(int32_t, frame, 0x24);
        int32_t oldv = FIELD(int32_t, self, 0x3ce4);
        int32_t v;
        int32_t clamped;

        if (xout < 0x23 && yout > base + 0x26c && yout < base + 0x2da) {
            v = oldv - 0x10;
        } else {
            v = oldv + 0x10;
        }
        FIELD(int32_t, self, 0x3ce4) = v;

        if (v >= 0x80) clamped = 0x80;
        else if (v <= 0) clamped = 0;
        else clamped = v;
        FIELD(int32_t, self, 0x3ce4) = clamped;

        if (clamped == 0) {
            FIELD(uint8_t, self, 0x3b38) = 0;
        } else {
            FIELD(uint8_t, self, 0x3b38) = 1;
            if (clamped == 0x80) {
                FIELD(uint8_t, self, 0x3c08) = 0;
            } else {
                uint32_t idx = ((uint32_t)clamped - 0x80u) & 0x1ffu;
                int32_t tableVal = FIELD(int32_t, (void *)(0x00a52ee8u + idx * 4u), 0);
                if (tableVal == 0x10000) {
                    FIELD(uint8_t, self, 0x3c08) = 0;
                } else {
                    uint32_t vt = FIELD(uint32_t, self, 0x3b44);
                    uint32_t fn = FIELD(uint32_t, (void *)vt, 0x38);
                    int32_t p1;
                    int32_t p2;
                    int32_t h1;
                    int32_t h2;

                    CALL_THIS(fn, (void *)(self + 0x3b44),
                              (void *)(frame + 0x1c), (void *)(frame + 0x18));

                    p1 = (int32_t)((uint32_t)FIELD(int32_t, frame, 0x1c) * (uint32_t)tableVal);
                    p2 = (int32_t)((uint32_t)FIELD(int32_t, frame, 0x18) * (uint32_t)tableVal);
                    p1 = Sar32(p1, 16);
                    p2 = Sar32(p2, 16);
                    p1 = (int32_t)((uint32_t)p1 & 0xfffffffeu);
                    p2 = (int32_t)((uint32_t)p2 & 0xfffffffeu);

                    FIELD(int32_t, self, 0x3be4) = p1;
                    FIELD(int32_t, self, 0x3be8) = p2;

                    h1 = (int32_t)(0u - (uint32_t)Sar32(p1, 1));
                    h2 = (int32_t)(0u - (uint32_t)Sar32(p2, 1));
                    FIELD(int32_t, self, 0x3bec) = h1;
                    FIELD(int32_t, self, 0x3bf0) = h2;
                    FIELD(uint8_t, self, 0x3c08) = 1;
                }
            }
        }
    }

    {
        uint32_t vt10 = FIELD(uint32_t, self, 0x10);
        uint32_t nowFn = FIELD(uint32_t, (void *)vt10, 0x2c);
        uint32_t now = CALL_THIS(nowFn, (void *)(self + 0x10));

        if (FIELD(uint32_t, self, 0x10c) == now &&
            GAME_VAR(uint8_t, 0x005f33ad) == 0) {
            if (GAME_VAR(uint8_t, 0x005f33ac) != 0) {
                int32_t idx = 0;
                int32_t ebx;
                uint32_t esi;

                while (idx < Vec_CountCap10(FIELD(uint32_t, self, 0x228))) {
                    CALL_THIS(0x46d980, self, (uint32_t)idx);
                    idx++;
                }

                esi = (uint32_t)idx << 4;
                ebx = 0;
                for (;;) {
                    uint32_t obj = FIELD(uint32_t, self, 0x228);
                    int32_t cnt = Vec_Count(obj);
                    int32_t remain = 10 - cnt;
                    uint32_t arr;
                    uint32_t p;

                    if (remain <= 0) remain = 0;
                    if (ebx >= remain) break;

                    arr = FIELD(uint32_t, (void *)obj, 0x54);
                    p = FIELD(uint32_t, (void *)arr, esi + 4u);
                    FIELD(uint8_t, (void *)p, 4) = 0;
                    CALL_THIS(0x46ca60, self, (uint32_t)idx, 0u);

                    idx++;
                    esi += 0x10u;
                    ebx++;
                }
                GAME_VAR(uint8_t, 0x005f33ac) = 0;
            }
        } else {
            uint32_t outerPtr;
            uint32_t objBase;
            int32_t idx = 0;

            if (GAME_VAR(uint8_t, 0x005f33ae) != 0) {
                uint32_t obj = FIELD(uint32_t, self, 0x228);
                uint32_t flag = (FIELD(uint32_t, (void *)obj, 0xbf4) != 0) ? 1u : 0u;
                CALL_THIS(0x46cdc0, self, flag);
            }

            outerPtr = (uint32_t)(self + 0x1974);
            objBase = (uint32_t)(self + 0x8ec);

            FIELD(uint32_t, frame, 0x18) = 0;
            FIELD(uint32_t, frame, 0x1c) = outerPtr;
            FIELD(uint32_t, frame, 0x14) = objBase;

            for (;;) {
                uint32_t obj228 = FIELD(uint32_t, self, 0x228);
                int32_t cnt = Vec_CountCap10(obj228);
                uint32_t now2;
                uint32_t begin;
                uint32_t entryIndex;
                uint32_t entryPtr;
                uint32_t cardId;
                uint32_t lookup;
                uint32_t value;
                uint32_t baseObj;
                uint32_t strPtr;
                uint32_t len;
                uint32_t res;
                uint8_t *tmp;
                uint32_t val1;
                uint32_t val2;
                uint32_t v;
                int32_t widx;
                uint8_t *widgetPtr;

                if (idx >= cnt) break;

                {
                    uint32_t vt10 = FIELD(uint32_t, self, 0x10);
                    uint32_t nowFn = FIELD(uint32_t, (void *)vt10, 0x2c);
                    now2 = CALL_THIS(nowFn, (void *)(self + 0x10));
                }

                begin = FIELD(uint32_t, (void *)obj228, 0xe4);
                entryIndex = now2 + (uint32_t)idx;
                entryPtr = FIELD(uint32_t, (void *)(begin + entryIndex * 16u), 4);
                cardId = FIELD(uint32_t, (void *)entryPtr, 0);

                lookup = CALL_CDECL(0x5be190, cardId);
                value = (lookup == 0) ? 0xf4u : 0x47daffu;
                baseObj = FIELD(uint32_t, frame, 0x14);
                CALL_THIS(0x544b30, (void *)baseObj, value);

                strPtr = CALL_CDECL(0x402290, cardId);

                FIELD(uint32_t, frame, 0x2c) = strPtr;
                FIELD(uint8_t, frame, 0x30) = ORIG_STACK(uint8_t, 0x12);
                CALL_THIS(0x402850, (void *)(frame + 0x30), 0u);

                len = 0;
                while (((const char *)strPtr)[len] != '\0') len++;
                FIELD(uint32_t, frame, 0x28) = len;

                res = CALL_THIS(0x402980, (void *)(frame + 0x30), len, 1u);
                if ((res & 0xffu) != 0) {
                    uint32_t src = FIELD(uint32_t, frame, 0x2c);
                    uint32_t dst = FIELD(uint32_t, frame, 0x34);
                    uint32_t n = FIELD(uint32_t, frame, 0x28);
                    uint32_t k;
                    for (k = 0; k < n; k++) {
                        FIELD(uint8_t, (void *)dst, k) = FIELD(uint8_t, (void *)src, k);
                    }
                    CALL_THIS(0x402960, (void *)(frame + 0x30), n);
                }

                baseObj = FIELD(uint32_t, frame, 0x14);
                CALL_THIS(0x544f80, (void *)baseObj, (void *)(frame + 0x30));
                CALL_THIS(0x402850, (void *)(frame + 0x30), 1u);

                CALL_THIS(0x564900, (void *)(baseObj - 0x80u));

                val1 = CALL_CDECL(0x4027b0, cardId) & 0xffffu;
                tmp = frame - 0x14;
                FIELD(uint32_t, frame - 4, 0) = val1;
                FIELD(uint32_t, frame, 0x2c) = (uint32_t)tmp;
                CALL_THIS(0x40e960, (void *)tmp, 0x005ec408u, (void *)(frame + 0x12));
                CALL_THIS(0x46fc10, (void *)(outerPtr - 0x870u),
                          FIELD(uint32_t, tmp, 0),
                          FIELD(uint32_t, tmp, 4),
                          FIELD(uint32_t, tmp, 8),
                          FIELD(uint32_t, tmp, 12),
                          val1);

                val2 = CALL_CDECL(0x402800, cardId) & 0xffffu;
                tmp = frame - 0x14;
                FIELD(uint32_t, frame - 4, 0) = val2;
                FIELD(uint32_t, frame, 0x2c) = (uint32_t)tmp;
                CALL_THIS(0x40e960, (void *)tmp, 0x005ec408u, (void *)(frame + 0x13));
                CALL_THIS(0x46fc10, (void *)outerPtr,
                          FIELD(uint32_t, tmp, 0),
                          FIELD(uint32_t, tmp, 4),
                          FIELD(uint32_t, tmp, 8),
                          FIELD(uint32_t, tmp, 12),
                          val2);

                v = CALL_CDECL(0x402650, cardId);
                widx = (int32_t)((v & 0xffffu) - 1u);
                CALL_THIS(0x46fe30, (void *)(outerPtr + 0x870u), (uint32_t)widx);

                if (CALL_CDECL(0x402690, cardId) != 0) {
                    widgetPtr = (uint8_t *)outerPtr + 0x10e0;
                    CALL_THIS(0x46ff50, widgetPtr, 8u, 0x10u);

                    v = CALL_CDECL(0x4025d0, cardId);
                    widx = (int32_t)((v & 0xffffu) - 1u);
                    CALL_THIS(0x46fe30, widgetPtr, (uint32_t)widx);

                    v = CALL_CDECL(0x4026c0, cardId);
                    widx = (int32_t)((v & 0xffffu) - 1u);
                    CALL_THIS(0x46fe30, (void *)(outerPtr + 0x1950u), (uint32_t)widx);

                    FIELD(uint8_t, (void *)outerPtr, 0x118c) = 1;
                    FIELD(uint8_t, (void *)outerPtr, 0x19fc) = 1;
                } else {
                    v = CALL_CDECL(0x402700, cardId);
                    if ((uint16_t)v != 0) {
                        widgetPtr = (uint8_t *)outerPtr + 0x10e0;
                        CALL_THIS(0x46ff50, widgetPtr, 9u, 0x10u);

                        v = CALL_CDECL(0x402700, cardId);
                        widx = (int32_t)((v & 0xffffu) - 1u);
                        CALL_THIS(0x46fe30, widgetPtr, (uint32_t)widx);

                        FIELD(uint8_t, (void *)outerPtr, 0x118c) = 1;
                    } else {
                        FIELD(uint8_t, (void *)outerPtr, 0x118c) = 0;
                    }
                }

                idx = (int32_t)FIELD(uint32_t, frame, 0x18);
                CALL_THIS(0x46d980, self, (uint32_t)idx);

                baseObj = FIELD(uint32_t, frame, 0x14);
                idx++;
                baseObj += 0xdcu;
                outerPtr += 0xd8u;

                FIELD(uint32_t, frame, 0x18) = (uint32_t)idx;
                FIELD(uint32_t, frame, 0x14) = baseObj;
                FIELD(uint32_t, frame, 0x1c) = outerPtr;
            }

            if (idx < 10) {
                uint32_t esi = (uint32_t)idx << 4;
                uint8_t *ediPtr = self + 0x455c + (uint32_t)idx * 0xd8;

                for (;;) {
                    uint32_t obj = FIELD(uint32_t, self, 0x228);
                    uint32_t arr = FIELD(uint32_t, (void *)obj, 0x54);
                    uint32_t p = FIELD(uint32_t, (void *)arr, esi + 4u);

                    FIELD(uint8_t, (void *)p, 4) = 0;
                    CALL_THIS(0x46ca60, self, (uint32_t)idx, 0u);
                    FIELD(uint8_t, ediPtr, 0) = 0;

                    esi += 0x10u;
                    idx++;
                    ediPtr += 0xd8;

                    if (esi >= 0xa0) break;
                }
            }
        }
    }

    {
        uint32_t val104 = FIELD(uint32_t, self, 0x104);
        uint32_t val110 = FIELD(uint32_t, self, 0x110);
        uint32_t nonzero = (val104 != 0) ? 1u : 0u;
        int skip = 0;

        if (nonzero == val110) {
            uint32_t vt = FIELD(uint32_t, self, 0x10);
            uint32_t nowFn = FIELD(uint32_t, (void *)vt, 0x2c);
            uint32_t now = CALL_THIS(nowFn, (void *)(self + 0x10));
            if (FIELD(uint32_t, self, 0x10c) == now &&
                GAME_VAR(uint8_t, 0x005f33ad) == 0) {
                skip = 1;
            }
        }

        if (!skip) {
            uint32_t obj16c = FIELD(uint32_t, self, 0x16c);
            uint32_t vt0 = VIRTUAL(obj16c, 0);
            uint32_t index;
            uint32_t vt11c;
            uint32_t fn8;
            uint32_t arr144;
            uint32_t arr17c;
            uint32_t idx2;
            uint32_t entryPtr;
            uint32_t mode;
            uint32_t vt10;
            uint32_t nowFn;
            uint32_t now2;

            FIELD(uint32_t, frame, 0x14) = 0;
            CALL_THIS(vt0, (void *)obj16c, (void *)(frame + 0x14));
            index = FIELD(uint32_t, frame, 0x14);

            vt11c = FIELD(uint32_t, self, 0x11c);
            fn8 = FIELD(uint32_t, (void *)vt11c, 8);
            CALL_THIS(fn8, (void *)(self + 0x11c), index, 0xffffffffu);

            arr144 = FIELD(uint32_t, self, 0x144);
            FIELD(uint32_t, (void *)arr144, index * 4u) = 0;

            arr17c = FIELD(uint32_t, self, 0x17c);
            idx2 = FIELD(uint32_t, frame, 0x14);
            entryPtr = FIELD(uint32_t, (void *)arr17c, idx2 * 8u + 4u);
            CALL_THIS(0x4b1760, (void *)(self + 0x1a8),
                      entryPtr, 0u, 0u, 0u, 0u, 0u);

            mode = (FIELD(uint32_t, self, 0x104) == 0) ? 1u : 0u;
            CALL_THIS(0x46da60, self, (void *)(self + 0x1a8), mode);

            FIELD(uint32_t, self, 0x110) =
                (FIELD(uint32_t, self, 0x104) != 0) ? 1u : 0u;

            vt10 = FIELD(uint32_t, self, 0x10);
            nowFn = FIELD(uint32_t, (void *)vt10, 0x2c);
            now2 = CALL_THIS(nowFn, (void *)(self + 0x10));
            FIELD(uint32_t, self, 0x10c) = now2;

            GAME_VAR(uint8_t, 0x005f33ad) = 0;
            GAME_VAR(uint8_t, 0x005f33ae) = 1;
        }
    }

    {
        uint32_t obj = FIELD(uint32_t, self, 0x228);
        uint32_t begin = FIELD(uint32_t, (void *)obj, 0xe4);
        int full = 0;
        uint8_t state;

        if (begin != 0) {
            uint32_t end = FIELD(uint32_t, (void *)obj, 0xe8);
            int32_t masked = (int32_t)((end - begin) & 0xfffffff0u);
            if (masked > 0xa0) full = 1;
        }

        state = FIELD(uint8_t, self, 0x4c);
        if (full) {
            if (state != 1) {
                FIELD(uint8_t, self, 0x4c) = 1;
                FIELD(uint32_t, self, 0x44) = 0xffffffffu;
            }
        } else {
            if (state != 0) {
                FIELD(uint8_t, self, 0x4c) = 0;
                FIELD(uint32_t, self, 0x44) = 0xffffffffu;
            }
        }
    }

    {
        uint32_t obj = FIELD(uint32_t, self, 0x228);
        int32_t cnt = Vec_Count(obj);

        FIELD(uint32_t, self, 0x68) = 0;
        FIELD(int32_t, self, 0x6c) = (int32_t)((uint32_t)cnt - 10u);

        {
            uint32_t p337c = GAME_VAR(uint32_t, 0x005f337c);
            uint32_t start = FIELD(uint32_t, (void *)p337c, 0x14);
            int doCall = 0;

            if (start == 0) {
                doCall = 1;
            } else {
                uint32_t end = FIELD(uint32_t, (void *)p337c, 0x18);
                if (((end - start) & 0xfffffff0u) == 0) doCall = 1;
            }

            if (doCall && GAME_VAR(uint8_t, 0x005f3395) == 0) {
                uint32_t vt = FIELD(uint32_t, self, 0x10);
                uint32_t fn = FIELD(uint32_t, (void *)vt, 0x34);
                CALL_THIS(fn, (void *)(self + 0x10));
            }
        }

        {
            uint32_t vt = FIELD(uint32_t, self, 0x10);
            uint32_t fn = FIELD(uint32_t, (void *)vt, 0x2c);
            uint32_t result = CALL_THIS(fn, (void *)(self + 0x10));
            GAME_VAR(uint32_t, 0x005ebf10) = result;
        }
    }
}
