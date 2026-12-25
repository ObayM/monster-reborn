#include "../types/std.h"

/* the ref n places before another */
static SharedRef *ref_before(SharedRef *ref, uint32_t n)
{
    return (SharedRef *)((uint32_t)ref - n * 16);
}

/* the ref n places after another */
static SharedRef *ref_after(SharedRef *ref, uint32_t n)
{
    return (SharedRef *)((uint32_t)ref + n * 16);
}

/* lets go of what `to` holds and joins it into the ring of `from` */
static void assign_ref(SharedRef *to, SharedRef *from)
{
    VCALL(to, 4);
    if (from->next) {
        to->next = from;
        to->prev = from->prev;
        from->prev->next = to;
        from->prev = to;
    }
    to->obj = from->obj;
}

/* how many refs lie between two places in the vector */
static uint32_t refs_between(SharedRef *from, SharedRef *to)
{
    return (uint32_t)((int32_t)((uint32_t)to - (uint32_t)from) >> 4);
}

/* std::vector<SharedRef>::insert(pos, n, value) */
GAME_FN(0x40c570, THISCALL, void, Vector_InsertEffectRefs, (Vector *self, SharedRef *pos, uint32_t n, SharedRef *value)) {
    SharedRef *first = (SharedRef *)self->first;
    SharedRef *end = (SharedRef *)self->last;
    SharedRef *room = (SharedRef *)self->end;

    if (refs_between(end, room) >= n) {
        if (refs_between(pos, end) >= n) {
            if (n == 0) return;
            SharedRef *dst = end;
            SharedRef *src;
            for (src = ref_before(end, n); src != end; src++) {
                CALL(SharedRef_CopyEffect, dst, src);
                dst++;
            }
            SharedRef *e = (SharedRef *)self->last;
            SharedRef *s = ref_before(e, n);
            SharedRef *d = e;
            while (pos != s) {
                s--;
                d--;
                if (d != s) assign_ref(d, s);
            }
            SharedRef *lim = ref_after(pos, n);
            SharedRef *p;
            for (p = pos; p != lim; p++) {
                if (p != value) assign_ref(p, value);
            }
            self->last += n * sizeof(SharedRef);
            return;
        }

        /* the new refs reach past the old end */
        SharedRef *dst = ref_after(pos, n);
        SharedRef *p;
        for (p = pos; p != end; p++) {
            CALL(SharedRef_CopyEffect, dst, p);
            dst++;
        }
        SharedRef *e = (SharedRef *)self->last;
        uint32_t cnt = n - refs_between(pos, e);
        while (cnt != 0) {
            CALL(SharedRef_CopyEffect, e, value);
            e++;
            cnt--;
        }
        SharedRef *e2 = (SharedRef *)self->last;
        for (p = pos; p != e2; p++) {
            CALL(SharedRef_Assign, p, value);
        }
        self->last += n * sizeof(SharedRef);
        return;
    }

    /* no room: build the new contents in a bigger block */
    {
        uint32_t grow = n;
        uint32_t size = 0;
        if (first) {
            uint32_t held = refs_between(first, end);
            if (n < held) grow = held;
            size = refs_between(first, end);
        }
        int32_t total = (int32_t)(grow + size);
        int32_t alloc = total < 0 ? 0 : total;
        uint32_t block = CALL(Mem_Alloc, (uint32_t)alloc << 4);
        SharedRef *dst = (SharedRef *)block;
        SharedRef *p;
        for (p = (SharedRef *)self->first; p != pos; p++) {
            CALL(SharedRef_CopyEffect, dst, p);
            dst++;
        }
        SharedRef *f = dst;
        uint32_t c;
        for (c = n; c != 0; c--) {
            CALL(SharedRef_CopyEffect, f, value);
            f++;
        }
        SharedRef *d2 = ref_after(dst, n);
        SharedRef *e = (SharedRef *)self->last;
        for (p = pos; p != e; p++) {
            CALL(SharedRef_CopyEffect, d2, p);
            d2++;
        }
        e = (SharedRef *)self->last;
        for (p = (SharedRef *)self->first; p != e; p++) {
            VCALL(p, 0, 0);
        }
        CALL(Mem_Free, FIELD(uint32_t, self, 4));
        uint32_t old_first = FIELD(uint32_t, self, 4);
        self->end = (uint8_t *)((uint32_t)total * 16 + block);
        if (old_first == 0) {
            self->first = (uint8_t *)block;
            self->last = (uint8_t *)(n * 16 + block);
        } else {
            self->first = (uint8_t *)block;
            self->last = (uint8_t *)(((uint32_t)((int32_t)((uint32_t)self->last - old_first) >> 4) + n) * 16 + block);
        }
    }
}
