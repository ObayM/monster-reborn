#include "../decomp.h"

typedef struct VSRef VSRef;
struct VSRef {
    void **vtbl;    /* 0x00 */
    uint32_t obj;   /* 0x04 */
    VSRef *next;    /* 0x08 */
    VSRef *prev;    /* 0x0c */
};
_Static_assert(offsetof(VSRef, obj) == 4 && offsetof(VSRef, next) == 8 && offsetof(VSRef, prev) == 0xc, "VSRef");

/* make d take over s's object: let go of what d holds, then join d into s's ring */
static void VSRef_InlineAssign_40c570(VSRef *d, VSRef *s) {
    CALL_THIS(((uint32_t *)d->vtbl)[1], d);
    if (s->next) {
        d->next = s;
        d->prev = s->prev;
        s->prev->next = d;
        s->prev = d;
    }
    d->obj = s->obj;
}

/* vector<SharedRef>::insert(pos, n, value) */
GAME_FN(0x40c570, THISCALL, void, Vector_InsertEffectRefs, (uint32_t self, VSRef *pos, uint32_t n, VSRef *val)) {
    VSRef *begin = FIELD(VSRef *, self, 4);
    VSRef *end = FIELD(VSRef *, self, 8);
    uint32_t capend = FIELD(uint32_t, self, 0xc);

    if ((uint32_t)((int32_t)(capend - (uint32_t)end) >> 4) >= n) {
        if ((uint32_t)((int32_t)((uint32_t)end - (uint32_t)pos) >> 4) >= n) {
            if (n == 0) return;
            VSRef *dst = end;
            VSRef *src;
            for (src = (VSRef *)((uint32_t)end - n * 16); src != end; src++) {
                CALL(SharedRef_CopyEffect, dst, src);
                dst++;
            }
            VSRef *e = FIELD(VSRef *, self, 8);
            VSRef *s = (VSRef *)((uint32_t)e - n * 16);
            VSRef *d = e;
            while (pos != s) {
                s--;
                d--;
                if (d != s) VSRef_InlineAssign_40c570(d, s);
            }
            VSRef *lim = (VSRef *)((uint32_t)pos + n * 16);
            VSRef *p;
            for (p = pos; p != lim; p++) {
                if (p != val) VSRef_InlineAssign_40c570(p, val);
            }
            FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 8) + n * 16;
            return;
        }
        {
            VSRef *dst = (VSRef *)((uint32_t)pos + n * 16);
            VSRef *p;
            for (p = pos; p != end; p++) {
                CALL(SharedRef_CopyEffect, dst, p);
                dst++;
            }
            VSRef *e = FIELD(VSRef *, self, 8);
            uint32_t cnt = n - ((uint32_t)((int32_t)((uint32_t)e - (uint32_t)pos) >> 4));
            while (cnt != 0) {
                CALL(SharedRef_CopyEffect, e, val);
                e++;
                cnt--;
            }
            VSRef *e2 = FIELD(VSRef *, self, 8);
            for (p = pos; p != e2; p++) {
                CALL(SharedRef_Assign, p, val);
            }
            FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 8) + n * 16;
            return;
        }
    }

    {
        uint32_t grow = n;
        uint32_t size = 0;
        if (begin) {
            uint32_t sz = (uint32_t)((int32_t)((uint32_t)end - (uint32_t)begin) >> 4);
            if (n < sz) grow = sz;
            size = (uint32_t)((int32_t)((uint32_t)end - (uint32_t)begin) >> 4);
        }
        int32_t total = (int32_t)(grow + size);
        int32_t alloc = total < 0 ? 0 : total;
        uint32_t nb = CALL(Mem_Alloc, (uint32_t)alloc << 4);
        VSRef *dst = (VSRef *)nb;
        VSRef *p;
        for (p = FIELD(VSRef *, self, 4); p != pos; p++) {
            CALL(SharedRef_CopyEffect, dst, p);
            dst++;
        }
        VSRef *f = dst;
        uint32_t c;
        for (c = n; c != 0; c--) {
            CALL(SharedRef_CopyEffect, f, val);
            f++;
        }
        VSRef *d2 = (VSRef *)((uint32_t)dst + n * 16);
        VSRef *e = FIELD(VSRef *, self, 8);
        for (p = pos; p != e; p++) {
            CALL(SharedRef_CopyEffect, d2, p);
            d2++;
        }
        e = FIELD(VSRef *, self, 8);
        for (p = FIELD(VSRef *, self, 4); p != e; p++) {
            CALL_THIS(((uint32_t *)p->vtbl)[0], p, 0);
        }
        CALL(Mem_Free, FIELD(uint32_t, self, 4));
        uint32_t ob = FIELD(uint32_t, self, 4);
        FIELD(uint32_t, self, 0xc) = (uint32_t)total * 16 + nb;
        if (ob == 0) {
            FIELD(uint32_t, self, 4) = nb;
            FIELD(uint32_t, self, 8) = n * 16 + nb;
        } else {
            FIELD(uint32_t, self, 4) = nb;
            FIELD(uint32_t, self, 8) = ((uint32_t)((int32_t)(FIELD(uint32_t, self, 8) - ob) >> 4) + n) * 16 + nb;
        }
    }
}
