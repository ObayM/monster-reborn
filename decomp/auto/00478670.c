#include "../decomp.h"

typedef struct ShElem ShElem;
struct ShElem {
    void *vtbl;     /* 0x00 */
    uint32_t obj;   /* 0x04 */
    ShElem *next;   /* 0x08 */
    ShElem *prev;   /* 0x0c */
};
_Static_assert(offsetof(ShElem, obj) == 4 && offsetof(ShElem, next) == 8 && offsetof(ShElem, prev) == 0xc, "ShElem");

static void ShElem_AssignInl_478670(ShElem *d, ShElem *s) {
    CALL_THIS(((uint32_t *)d->vtbl)[1], d);
    if (s->next) {
        d->next = s;
        d->prev = s->prev;
        s->prev->next = d;
        s->prev = d;
    }
    d->obj = s->obj;
}

/* vector<ShElem>::insert(pos, n, value) with 16-byte elements */
GAME_FN(0x478670, THISCALL, void, Vector_InsertN_478670, (uint32_t *self, ShElem *pos, uint32_t n, ShElem *val)) {
    ShElem *end = (ShElem *)self[2];
    if ((uint32_t)(((int32_t)((char *)self[3] - (char *)end)) >> 4) < n) {
        ShElem *begin = (ShElem *)self[1];
        uint32_t grow;
        int32_t size, total, alloc;
        ShElem *buf, *d, *s, *e;
        if (begin == 0) {
            grow = n;
        } else {
            uint32_t sz = (uint32_t)(((int32_t)((char *)end - (char *)begin)) >> 4);
            grow = (n < sz) ? sz : n;
        }
        if (begin == 0) size = 0;
        else size = ((int32_t)((char *)end - (char *)begin)) >> 4;
        total = (int32_t)grow + size;
        alloc = total < 0 ? 0 : total;
        buf = (ShElem *)CALL(new_54a1d0, (uint32_t)alloc << 4);
        d = buf;
        for (s = (ShElem *)self[1]; s != pos; s++) {
            CALL(ListNode_Link_479500, d, s);
            d++;
        }
        {
            ShElem *f = d;
            uint32_t c = n;
            if (c != 0) {
                while (c != 0) {
                    CALL(ListNode_Link_479500, f, val);
                    f++;
                    c--;
                }
            }
        }
        d = d + n;
        e = (ShElem *)self[2];
        for (s = pos; s != e; s++) {
            CALL(ListNode_Link_479500, d, s);
            d++;
        }
        e = (ShElem *)self[2];
        for (s = (ShElem *)self[1]; s != e; s++) {
            CALL_THIS(((uint32_t *)s->vtbl)[0], s, 0);
        }
        CALL(sub_54a2d0, self[1]);
        {
            uint32_t old = self[1];
            self[3] = ((uint32_t)total << 4) + (uint32_t)buf;
            if (old == 0) {
                self[1] = (uint32_t)buf;
                self[2] = (n << 4) + (uint32_t)buf;
            } else {
                self[1] = (uint32_t)buf;
                self[2] = ((uint32_t)((((int32_t)(self[2] - old)) >> 4) + (int32_t)n) << 4) + (uint32_t)buf;
            }
        }
        return;
    }
    if ((uint32_t)(((int32_t)((char *)end - (char *)pos)) >> 4) < n) {
        uint32_t bytes = n << 4;
        ShElem *p, *dst, *e2;
        uint32_t cnt;
        dst = (ShElem *)((char *)pos + bytes);
        for (p = pos; p != end; p++) {
            CALL(ListNode_Link_479500, dst, p);
            dst++;
        }
        e2 = (ShElem *)self[2];
        cnt = n - (uint32_t)(((int32_t)((char *)e2 - (char *)pos)) >> 4);
        while (cnt != 0) {
            CALL(ListNode_Link_479500, e2, val);
            e2++;
            cnt--;
        }
        e2 = (ShElem *)self[2];
        for (p = pos; p != e2; p++) {
            CALL(SharedRef_Assign, p, val);
        }
        self[2] = self[2] + bytes;
        return;
    }
    if (n != 0) {
        uint32_t bytes = n << 4;
        ShElem *src = (ShElem *)((char *)end - bytes);
        ShElem *dst = end;
        ShElem *p, *lim;
        for (p = src; p != end; p++) {
            CALL(ListNode_Link_479500, dst, p);
            dst++;
        }
        dst = (ShElem *)self[2];
        src = (ShElem *)((char *)dst - bytes);
        while (pos != src) {
            src--;
            dst--;
            if (dst != src) ShElem_AssignInl_478670(dst, src);
        }
        lim = (ShElem *)((char *)pos + bytes);
        for (p = pos; p != lim; p++) {
            if (p != val) ShElem_AssignInl_478670(p, val);
        }
        self[2] = self[2] + bytes;
    }
}
