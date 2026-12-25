#include "../decomp.h"

typedef struct SVElem SVElem;
struct SVElem {
    void **vtbl;    /* 0x00 */
    uint32_t obj;   /* 0x04 */
    SVElem *next;   /* 0x08 */
    SVElem *prev;   /* 0x0c */
};
typedef struct SVec SVec;
struct SVec {
    uint32_t pad;   /* 0x00 */
    SVElem *begin;  /* 0x04 */
    SVElem *end;    /* 0x08 */
    SVElem *cap;    /* 0x0c */
};
_Static_assert(offsetof(SVElem, obj) == 4 && offsetof(SVElem, next) == 8 && offsetof(SVElem, prev) == 0xc, "SVElem");
_Static_assert(offsetof(SVec, begin) == 4 && offsetof(SVec, end) == 8 && offsetof(SVec, cap) == 0xc, "SVec");

static void SVElem_AssignInline_482df0(SVElem *d, SVElem *s) {
    CALL_THIS(((uint32_t *)d->vtbl)[1], d);
    if (s->next != NULL) {
        d->next = s;
        d->prev = s->prev;
        s->prev->next = d;
        s->prev = d;
    }
    d->obj = s->obj;
}

/* vector<SharedRef>::insert(pos, n, value) */
GAME_FN(0x482df0, THISCALL, void, SharedRefVec_InsertN, (SVec *self, SVElem *pos, uint32_t n, SVElem *val)) {
    SVElem *end = self->end;
    if (n <= (uint32_t)(((int32_t)((char *)self->cap - (char *)end)) >> 4)) {
        if (n <= (uint32_t)(((int32_t)((char *)end - (char *)pos)) >> 4)) {
            if (n != 0) {
                SVElem *d = end;
                SVElem *s;
                for (s = end - n; s != end; s++) {
                    CALL(ShRef_CopyConstruct, d, s);
                    d++;
                }
                end = self->end;
                s = self->end - n;
                while (pos != s) {
                    SVElem *s2 = s - 1;
                    SVElem *e2 = end - 1;
                    s = s2;
                    end = e2;
                    if (e2 != s2) SVElem_AssignInline_482df0(e2, s2);
                }
                {
                    SVElem *q = pos + n;
                    for (; pos != q; pos++) {
                        if (pos != val) SVElem_AssignInline_482df0(pos, val);
                    }
                }
                self->end = (SVElem *)((char *)self->end + n * 16);
            }
            return;
        } else {
            SVElem *p = pos + n;
            SVElem *q;
            SVElem *d;
            int32_t cnt;
            for (q = pos; q != end; q++) {
                CALL(ShRef_CopyConstruct, p, q);
                p++;
            }
            d = self->end;
            cnt = (int32_t)n - (((int32_t)((char *)d - (char *)pos)) >> 4);
            for (; cnt != 0; cnt--) {
                CALL(ShRef_CopyConstruct, d, val);
                d++;
            }
            end = self->end;
            for (; pos != end; pos++) {
                CALL(SharedRef_Assign, pos, val);
            }
            self->end = (SVElem *)((char *)self->end + n * 16);
            return;
        }
    } else {
        SVElem *begin = self->begin;
        uint32_t len;
        int32_t oldlen, newcap, alloc;
        SVElem *mem, *d, *s, *e;
        uint32_t cnt;
        len = n;
        if (begin != NULL) {
            uint32_t l2 = (uint32_t)(((int32_t)((char *)end - (char *)begin)) >> 4);
            if (!(n >= l2 + 0 && 0) && n < l2) len = l2;
        }
        if (begin == NULL) oldlen = 0;
        else oldlen = ((int32_t)((char *)end - (char *)begin)) >> 4;
        newcap = (int32_t)len + oldlen;
        alloc = newcap;
        if (alloc < 0) alloc = 0;
        mem = (SVElem *)CALL(new_54a1d0, (uint32_t)alloc << 4);
        d = mem;
        for (s = self->begin; s != pos; s++) {
            CALL(ShRef_CopyConstruct, d, s);
            d++;
        }
        for (cnt = n; cnt != 0; cnt--) {
            CALL(ShRef_CopyConstruct, d, val);
            d++;
        }
        e = self->end;
        for (s = pos; s != e; s++) {
            CALL(ShRef_CopyConstruct, d, s);
            d++;
        }
        e = self->end;
        for (s = self->begin; s != e; s++) {
            CALL_THIS(((uint32_t *)s->vtbl)[0], s, 0);
        }
        CALL(sub_54a2d0, self->begin);
        {
            SVElem *ob = self->begin;
            self->cap = (SVElem *)((char *)mem + (uint32_t)newcap * 16);
            if (ob != NULL) {
                int32_t l = ((int32_t)((char *)self->end - (char *)ob)) >> 4;
                self->begin = mem;
                self->end = (SVElem *)((char *)mem + ((uint32_t)l + n) * 16);
            } else {
                self->begin = mem;
                self->end = (SVElem *)((char *)mem + n * 16);
            }
        }
    }
}
