#include "../decomp.h"

/* Looks up a slot by packed id, assigns a freshly built object into it via a shared-ref list, then notifies the matching object */
GAME_FN(0x41d160, THISCALL, void, sub_41d160_41d160, (uint32_t self, uint32_t arg2, uint16_t *arg3)) {
    uint32_t L[4];
    uint32_t T[4];
    uint32_t tmp;
    uint32_t v;
    uint32_t esi, p, w;
    uint32_t Lp = (uint32_t)L;

    v = *arg3;
    L[1] = 0;
    L[0] = 0x5da440;
    L[3] = 0;
    L[2] = 0;
    p = CALL_CDECL(0x54a1d0, 0xb8);
    tmp = p;
    if (p == 0) {
        esi = 0;
    } else {
        esi = CALL_THIS(0x4182e0, p, arg2);
    }
    CALL_THIS(FIELD(uint32_t, (void *)L[0], 4), Lp);
    if (esi != 0) {
        L[1] = esi;
        L[3] = Lp;
        L[2] = Lp;
    }

    if ((v & 0x3e) == 0x16) {
        T[0] = 0x5da440;
        if (L[2] != 0) {
            T[2] = Lp;
            T[3] = L[3];
            FIELD(uint32_t, (void *)L[3], 8) = (uint32_t)T;
            L[3] = (uint32_t)T;
        } else {
            T[2] = 0;
            T[3] = 0;
        }
        T[1] = L[1];
        CALL_THIS(0x41e990, self + 0x460 * (v & 1), T[0], T[1], T[2], T[3]);
        CALL_THIS(0x41e360, self);
    } else {
        uint32_t idx, s;
        w = v & 0xffff;
        if ((uint16_t)(v & 0x3e) < 0x14) {
            idx = ((w >> 6) & 0xff) + ((w >> 1) & 0x1f);
        } else {
            idx = (w >> 1) & 0x1f;
        }
        s = self + (idx + 70 * (w & 1) + 1) * 16;
        if (s != Lp) {
            CALL_THIS(FIELD(uint32_t, (void *)FIELD(uint32_t, (void *)s, 0), 4), s);
            if (L[2] != 0) {
                FIELD(uint32_t, (void *)s, 8) = Lp;
                FIELD(uint32_t, (void *)s, 0xc) = L[3];
                FIELD(uint32_t, (void *)L[3], 8) = s;
                L[3] = s;
            }
            FIELD(uint32_t, (void *)s, 4) = L[1];
            v = (v & 0xffff0000u) | (v & 0xffff);
        }
        w = v & 0xffff;
        esi = CALL_CDECL(0x41cf60, w & 1, (w >> 1) & 0x1f);
        if (esi != 0) {
            uint16_t *r;
            uint32_t vt, b, c, res;
            r = (uint16_t *)CALL_THIS(0x418b50, esi, (uint32_t)&tmp);
            v = (v & 0xffff0000u) | *r;
            CALL_THIS(FIELD(uint32_t, (void *)FIELD(uint32_t, (void *)esi, 0), 0x1c), esi);
            b = (v >> 1) & 0x1f;
            if ((int32_t)b >= 0xc && (int32_t)b <= 0xf) {
                vt = FIELD(uint32_t, (void *)esi, 0);
                w = v & 0xffff;
                r = (uint16_t *)CALL_THIS(0x418b50, esi, (uint32_t)&tmp);
                c = (*r >> 6) & 0xff;
                res = CALL_CDECL(0x570230, w & 1, (w >> 1) & 0x1f, c);
                CALL_THIS(FIELD(uint32_t, (void *)vt, 0x10), esi, res & 0xffff);
            }
        }
    }

    {
        uint32_t ptr = L[1];
        uint32_t e;
        CALL_THIS(0x4189d0, ptr, (uint32_t)&v);
        CALL_THIS(0x418a80, ptr);
        L[0] = 0x5da440;
        e = L[2];
        if (e != 0) {
            if (e == Lp) {
                if (L[1] != 0) {
                    CALL_THIS(FIELD(uint32_t, (void *)FIELD(uint32_t, (void *)L[1], 0), 0), L[1], 1);
                }
            } else {
                FIELD(uint32_t, (void *)e, 0xc) = L[3];
                FIELD(uint32_t, (void *)L[3], 8) = L[2];
            }
        }
    }
}
