#include "../types/std.h"

/* std::vector<SharedRef>, laid out as Visual C++ 6 kept it */
typedef struct RefVec RefVec;
struct RefVec {
    uint32_t pad;           /* 0x00  the allocator byte */
    SharedRef *first;       /* 0x04 */
    SharedRef *last;        /* 0x08  one past the last element */
    SharedRef *cap;         /* 0x0c  one past the room there is */
};
_Static_assert(offsetof(RefVec, first) == 4 && offsetof(RefVec, last) == 8 && offsetof(RefVec, cap) == 0xc, "RefVec");

/* one element assigned to another: the virtual assignment, the ring splice and the key copy */
static void SharedRef_AssignInline(SharedRef *dst, SharedRef *src) {
    CALL_THIS(((uint32_t *)dst->vtbl)[1], dst);
    if (src->next != NULL) {
        dst->next = src;
        dst->prev = src->prev;
        src->prev->next = dst;
        src->prev = dst;
    }
    dst->obj = src->obj;
}

/* vector<SharedRef>::insert(pos, count, value) */
GAME_FN(0x482df0, THISCALL, void, Vector_InsertKeyRefs, (RefVec *self, SharedRef *pos, uint32_t count, SharedRef *value)) {
    SharedRef *last = self->last;
    if (count <= (uint32_t)(self->cap - last)) {
        if (count <= (uint32_t)(last - pos)) {
            /* the tail after pos is long enough: open a gap by shifting it up */
            if (count == 0) return;
            SharedRef *dst = last;
            SharedRef *src;
            for (src = last - count; src != last; src++) {
                CALL(SharedRef_CopyKey, dst, src);
                dst++;
            }
            dst = self->last;
            src = dst - count;
            while (pos != src) {
                --src;
                --dst;
                if (dst != src) SharedRef_AssignInline(dst, src);
            }
            SharedRef *stop = pos + count;
            for (; pos != stop; pos++) {
                if (pos != value) SharedRef_AssignInline(pos, value);
            }
            self->last += count;
            return;
        }
        /* only a short tail follows pos: copy it up, fill the gap with value, assign the rest */
        SharedRef *dst = pos + count;
        SharedRef *src;
        for (src = pos; src != last; src++) {
            CALL(SharedRef_CopyKey, dst, src);
            dst++;
        }
        dst = self->last;
        int32_t fill = (int32_t)count - (int32_t)(dst - pos);
        for (; fill != 0; fill--) {
            CALL(SharedRef_CopyKey, dst, value);
            dst++;
        }
        SharedRef *stop = self->last;
        for (; pos != stop; pos++) {
            CALL(SharedRef_Assign, pos, value);
        }
        self->last += count;
        return;
    }
    /* not enough room: build a new array and let go of the old one */
    SharedRef *first = self->first;
    int32_t oldsize = first != NULL ? (int32_t)(last - first) : 0;
    uint32_t grow = count;
    if (first != NULL && count < (uint32_t)oldsize) grow = (uint32_t)oldsize;
    int32_t newcap = oldsize + (int32_t)grow;
    int32_t alloc = newcap < 0 ? 0 : newcap;
    SharedRef *mem = (SharedRef *)CALL(Mem_Alloc, (uint32_t)alloc << 4);
    SharedRef *dst = mem;
    SharedRef *src;
    for (src = self->first; src != pos; src++) {
        CALL(SharedRef_CopyKey, dst, src);
        dst++;
    }
    uint32_t i;
    for (i = count; i != 0; i--) {
        CALL(SharedRef_CopyKey, dst, value);
        dst++;
    }
    SharedRef *stop = self->last;
    for (src = pos; src != stop; src++) {
        CALL(SharedRef_CopyKey, dst, src);
        dst++;
    }
    stop = self->last;
    for (src = self->first; src != stop; src++) {
        CALL_THIS(((uint32_t *)src->vtbl)[0], src, 0);
    }
    CALL(Mem_Free, self->first);
    SharedRef *old_first = self->first;
    self->cap = mem + newcap;
    if (old_first != NULL) {
        uint32_t size = (uint32_t)(int32_t)(self->last - old_first);
        self->first = mem;
        self->last = mem + (size + count);
    } else {
        self->first = mem;
        self->last = mem + count;
    }
}
