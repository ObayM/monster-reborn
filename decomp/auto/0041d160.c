#include "../decomp.h"

/* Looks up a slot by packed id, installs a freshly built object into it via a shared-ref list, then notifies the matching record */
GAME_FN(0x41d160, THISCALL, void, CardViews_Create, (uint32_t self, uint32_t arg2, uint16_t *arg3)) {
    uint32_t byval[4];
    uint8_t *base = (uint8_t *)guest_frame();
    uint32_t Lp = (uint32_t)(base + 0x14);
    uint16_t v0 = *arg3;
    uint32_t p, esi, vtL;

    FIELD(uint16_t, base, 0x10) = v0;
    FIELD(uint32_t, base, 0x18) = 0;
    FIELD(uint32_t, base, 0x14) = ADDR(SharedRef_CardViewVtable);
    FIELD(uint32_t, base, 0x20) = 0;
    FIELD(uint32_t, base, 0x1c) = 0;

    p = CALL(Mem_Alloc, 0xb8);
    FIELD(uint32_t, base, 0x38) = p;

    if (p == 0) {
        esi = 0;
    } else {
        esi = CALL(CardView_Construct, p, arg2);
    }

    vtL = FIELD(uint32_t, base, 0x14);
    CALL_THIS(FIELD(uint32_t, (void *)vtL, 4), Lp);

    if (esi != 0) {
        FIELD(uint32_t, base, 0x18) = esi;
        FIELD(uint32_t, base, 0x20) = Lp;
        FIELD(uint32_t, base, 0x1c) = Lp;
    }

    if ((v0 & 0x3e) == 0x16) {
        uint8_t *T = (uint8_t *)byval;
        uint32_t Tp = (uint32_t)T;
        uint32_t lc;

        FIELD(uint32_t, base, 0x38) = Tp;
        FIELD(uint32_t, T, 0) = ADDR(SharedRef_CardViewVtable);

        if (FIELD(uint32_t, base, 0x1c) != 0) {
            FIELD(uint32_t, T, 8) = Lp;
            FIELD(uint32_t, T, 0xc) = FIELD(uint32_t, base, 0x20);
            lc = FIELD(uint32_t, base, 0x20);
            FIELD(uint32_t, (void *)lc, 8) = Tp;
            FIELD(uint32_t, base, 0x20) = Tp;
        } else {
            FIELD(uint32_t, T, 8) = 0;
            FIELD(uint32_t, T, 0xc) = 0;
        }

        FIELD(uint32_t, T, 4) = FIELD(uint32_t, base, 0x18);

        CALL(Vector_PushCardView,
                  self + ((uint32_t)(FIELD(uint16_t, base, 0x10) & 1) * 0x460u),
                  FIELD(uint32_t, T, 0),
                  FIELD(uint32_t, T, 4),
                  FIELD(uint32_t, T, 8),
                  FIELD(uint32_t, T, 0xc));
        CALL(CardViews_RenumberHands, self);
    } else {
        uint16_t sel = (uint16_t)(v0 & 0x3e);
        uint32_t idx, parity, s, w, rec;

        if (sel < 0x14) {
            idx = ((uint32_t)(v0 >> 6) & 0xffu) + ((uint32_t)(v0 >> 1) & 0x1fu);
        } else {
            idx = (uint32_t)(v0 >> 1) & 0x1fu;
        }

        parity = (uint32_t)(v0 & 1);
        s = self + ((idx + 70u * parity + 1u) << 4);

        if (s != Lp) {
            uint32_t vts = FIELD(uint32_t, (void *)s, 0);
            CALL_THIS(FIELD(uint32_t, (void *)vts, 4), s);

            if (FIELD(uint32_t, base, 0x1c) != 0) {
                uint32_t lc;
                FIELD(uint32_t, (void *)s, 8) = Lp;
                FIELD(uint32_t, (void *)s, 0xc) = FIELD(uint32_t, base, 0x20);
                lc = FIELD(uint32_t, base, 0x20);
                FIELD(uint32_t, (void *)lc, 8) = s;
                FIELD(uint32_t, base, 0x20) = s;
            }
            FIELD(uint32_t, (void *)s, 4) = FIELD(uint32_t, base, 0x18);
        }

        w = FIELD(uint16_t, base, 0x10);
        rec = CALL(CardViews_GetPile, w & 1u, (w >> 1) & 0x1fu);

        if (rec != 0) {
            uint32_t rptr = CALL(CardView_GetSpot, rec, (uint32_t)(base + 0x38));
            uint32_t vt0, w2, b;

            FIELD(uint16_t, base, 0x10) = FIELD(uint16_t, (void *)rptr, 0);

            vt0 = FIELD(uint32_t, (void *)rec, 0);
            CALL_THIS(FIELD(uint32_t, (void *)vt0, 0x1c), rec);

            w2 = FIELD(uint16_t, base, 0x10);
            b = (w2 >> 1) & 0x1fu;
            if (b >= 0x0cu && b <= 0x0fu) {
                uint32_t vt = FIELD(uint32_t, (void *)rec, 0);
                uint32_t rptr2 = CALL(CardView_GetSpot, rec, (uint32_t)(base + 0x38));
                uint32_t c = ((uint32_t)FIELD(uint16_t, (void *)rptr2, 0) >> 6) & 0xffu;
                uint32_t res = CALL(Card_IdAt, w2 & 1u, (w2 >> 1) & 0x1fu, c);
                CALL_THIS(FIELD(uint32_t, (void *)vt, 0x10), rec, res & 0xffffu);
            }
        }
    }

    {
        uint32_t obj = FIELD(uint32_t, base, 0x18);
        uint32_t e;

        CALL(CardView_MoveTo, obj, (uint32_t)(base + 0x10));
        CALL(CardView_SnapToSpot, obj);

        FIELD(uint32_t, base, 0x14) = ADDR(SharedRef_CardViewVtable);
        e = FIELD(uint32_t, base, 0x1c);

        if (e != 0) {
            if (e == Lp) {
                uint32_t o2 = FIELD(uint32_t, base, 0x18);
                if (o2 != 0) {
                    uint32_t vto = FIELD(uint32_t, (void *)o2, 0);
                    CALL_THIS(FIELD(uint32_t, (void *)vto, 0), o2, 1);
                }
            } else {
                uint32_t lc;
                FIELD(uint32_t, (void *)e, 0xc) = FIELD(uint32_t, base, 0x20);
                lc = FIELD(uint32_t, base, 0x20);
                FIELD(uint32_t, (void *)lc, 8) = FIELD(uint32_t, base, 0x1c);
            }
        }
    }
}
