/* Vector helpers */
#include "../types/asset_list.h"
#include "../types/image_list.h"

/* vector insert for 16-byte effect refs: puts ref at pos, growing the buffer when it's full, and returns the inserted element */
GAME_FN(0x40c3e0, THISCALL, uint32_t, Vector_InsertEffectRef, (Vector *self, uint32_t pos, uint32_t ref)) {
    uint32_t first = (uint32_t)self->first;
    uint32_t last = (uint32_t)self->last;
    uint32_t capacity_end = (uint32_t)self->end;
    int32_t index = ((int32_t)(pos - first)) >> 4;
    int32_t room = ((int32_t)(capacity_end - last)) >> 4;

    if ((uint32_t)room >= 1) {
        int32_t after = ((int32_t)(last - pos)) >> 4;
        if ((uint32_t)after >= 1) {
            /* there are elements behind pos: move them back one slot and drop ref into the gap */
            CALL_THIS(AT_Vector_CopyEffectRefs, self, last - 0x10, last, last);
            CALL(Vector_AssignRefsBackward, pos, (uint32_t)self->last - 0x10, (uint32_t)self->last);
            CALL(SharedRef_FillRange, pos, pos + 0x10, ref);
        } else {
            /* pos is the end of the elements: move them forward one slot and append ref */
            CALL_THIS(AT_Vector_CopyEffectRefs, self, pos, last, pos + 0x10);
            CALL_THIS(AT_SharedRef_FillEffect, self, (uint32_t)self->last,
                      (uint32_t)(1 - (((int32_t)((uint32_t)self->last - pos)) >> 4)), ref);
            CALL(SharedRef_FillRange, pos, (uint32_t)self->last, ref);
        }
        self->last = (uint8_t *)((uint32_t)self->last + 0x10);
        return (uint32_t)index * 16 + (uint32_t)self->first;
    }

    /* the buffer is full: build a new one with room for the count doubled, at least one more */
    int32_t grow;
    if (first == 0) {
        grow = 1;
    } else {
        grow = ((int32_t)(last - first)) >> 4;
        if (!((uint32_t)grow > 1)) grow = 1;
    }
    int32_t count;
    if (first == 0) count = 0;
    else count = ((int32_t)(last - first)) >> 4;
    int32_t total = count + grow;
    int32_t size = total;
    if (size < 0) size = 0;
    uint32_t memory = CALL(Mem_Alloc, (uint32_t)size << 4);

    uint32_t dst = memory;
    for (uint32_t p = (uint32_t)self->first; p != pos; p += 0x10) {
        CALL(SharedRef_CopyEffect, dst, p);
        dst += 0x10;
    }
    CALL(SharedRef_CopyEffect, dst, ref);
    dst += 0x10;
    CALL_THIS(AT_Vector_CopyEffectRefs, self, pos, (uint32_t)self->last, dst);
    CALL_THIS(AT_Vector_DestroyRefs, self, (uint32_t)self->first, (uint32_t)self->last);
    CALL(Mem_Free, (uint32_t)self->first);
    self->end = (uint8_t *)((uint32_t)total * 16 + memory);
    int32_t kept = (int32_t)CALL(Vector_CountRefs, self);
    self->first = (uint8_t *)memory;
    self->last = (uint8_t *)((uint32_t)(kept + 1) * 16 + memory);
    return (uint32_t)index * 16 + memory;
}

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

typedef struct VSRef VSRef;

struct VSRef {
    void **vtbl;    /* 0x00 */
    uint32_t obj;   /* 0x04 */
    VSRef *next;    /* 0x08 */
    VSRef *prev;    /* 0x0c */
};
_Static_assert(offsetof(VSRef, obj) == 4 && offsetof(VSRef, next) == 8 && offsetof(VSRef, prev) == 0xc, "VSRef");

/* copy-construct range of 16-byte elements from [first,last) to dest, returns end of dest */
GAME_FN(0x40c850, STDCALL, VSRef *, Vector_CopyEffectRefs, (VSRef *first, VSRef *last, VSRef *dest)) {
    if (first == last) {
        return dest;
    }
    while (first != last) {
        CALL(SharedRef_CopyEffect, dest, first);
        first++;
        dest++;
    }
    return dest;
}

/* copies the dword at src into dst, if dst is non-NULL */
GAME_FN(0x4138d0, CDECLCALL, void, Vector_ConstructDword, (uint32_t *dst, uint32_t *src)) {
    if (dst != NULL) {
        *dst = *src;
    }
}

/* vector<OwnedPtr>::erase(first, last): shifts the tail down and frees the displaced owned objects */
GAME_FN(0x413950, THISCALL, OwnedPtr *, OwnVec_Erase, (Vector *self, OwnedPtr *first, OwnedPtr *last)) {
    OwnedPtr *tail = (OwnedPtr *)self->last;
    OwnedPtr *dst = first;
    OwnedPtr *src = last;

    while (src != tail) {
        if (dst != src) {
            if (dst->ptr == src->ptr) {
                dst->owns = src->owns;
                src->owns = 0;
            } else {
                if (dst->owns != 0 && dst->ptr != NULL) {
                    void *obj = dst->ptr;
                    CALL_THIS(((uint32_t *)*(uint32_t *)obj)[0], obj, 1);
                }
                dst->owns = src->owns;
                src->owns = 0;
                dst->ptr = src->ptr;
            }
        }
        src++;
        dst++;
    }

    tail = (OwnedPtr *)self->last;
    for (OwnedPtr *p = dst; p != tail; p++) {
        if (p->owns != 0 && p->ptr != NULL) {
            void *obj = p->ptr;
            CALL_THIS(((uint32_t *)*(uint32_t *)obj)[0], obj, 1);
        }
    }
    self->last = (uint8_t *)dst;
    return first;
}

/* destroys each OwnedPtr in the range, the deleting destructor of anyone who is there */
GAME_FN(0x413a00, STDCALL, void, OwnVec_DestroyRange, (char *first, char *last)) {
    while (first != last) {
        OwnedPtr *slot = (OwnedPtr *)first;
        if (slot->owns && slot->ptr) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, slot->ptr, 0), 0), slot->ptr, 1);
        }
        first += 8;
    }
}

/* destroys the one object a slot of an owned vector may hold */
typedef struct RefHolder RefHolder;

struct RefHolder {
    uint8_t flag; /* 0x00 */
    uint32_t *obj; /* 0x04 */
};
_Static_assert(offsetof(RefHolder, flag) == 0 && offsetof(RefHolder, obj) == 4, "RefHolder");

GAME_FN(0x417fa0, CDECLCALL, void, OwnVec_DestroyElement, (RefHolder *self)) {
    if (self->flag != 0 && self->obj != 0) {
        CALL_THIS(((uint32_t *)*self->obj)[0], self->obj, 1);
    }
}

/* vector of {char flag; Obj *ptr} 8-byte entries: delete owned objects, free buffer, reset */
typedef struct VecEntry {
    uint8_t flag;       /* 0x00 */
    uint8_t pad[3];
    void **obj;         /* 0x04 */
} VecEntry;

typedef struct OwnVec {
    uint32_t unk0;      /* 0x00 */
    VecEntry *begin;    /* 0x04 */
    VecEntry *end;      /* 0x08 */
    uint32_t cap;       /* 0x0c */
} OwnVec;
_Static_assert(offsetof(OwnVec, begin) == 4 && offsetof(OwnVec, end) == 8 && offsetof(OwnVec, cap) == 0xc, "OwnVec");
_Static_assert(offsetof(VecEntry, obj) == 4, "VecEntry");

GAME_FN(0x41cd70, THISCALL, void, OwnVec_Clear, (OwnVec *self)) {
    VecEntry *end = self->end;
    for (VecEntry *entry = self->begin; entry != end; entry++) {
        if (entry->flag != 0 && entry->obj != NULL) {
            CALL_THIS(((uint32_t *)*entry->obj)[0], entry->obj, 1);
        }
    }
    CALL(Mem_Free, self->begin);
    self->begin = NULL;
    self->end = NULL;
    self->cap = 0;
}

/* One entry: a user count in front of the object it points to. */
typedef struct OwnedEntry {
    uint8_t users;
    uint32_t obj;
} OwnedEntry;

/* Deletes the objects and empties the vector but keeps its buffer. */
GAME_FN(0x41cdc0, THISCALL, void, OwnVec_DeleteAll, (Vector *self)) {
    OwnedEntry *begin = (OwnedEntry *)self->first;
    OwnedEntry *end = (OwnedEntry *)self->last;
    for (OwnedEntry *entry = begin; entry != end; entry++) {
        if (entry->users != 0) {
            uint32_t obj = entry->obj;
            if (obj != 0) {
                VCALL(obj, 0, 1);
            }
        }
    }
    self->last = (uint8_t *)begin;
}

/* inserts a 16-byte temporary built in its argument slots, retags its first word, then destroys or relinks it */
GAME_FN(0x41e990, THISCALL, void, Vector_PushCardView,
    (Vector *self, uint32_t ref_vtbl, uint32_t ref_obj, uint32_t ref_next, uint32_t ref_prev))
{
    volatile SharedRef *ref = STACK_ARGS(SharedRef, 0);

    CALL(Vector_InsertCardViews, self, self->last, 1, (uint32_t)(uintptr_t)ref);
    ref->vtbl = ADDR(CardViewRef_Vtable);

    volatile SharedRef *next = ref->next;
    if (next != NULL) {
        if (next == ref) {
            void *obj = ref->obj;
            if (obj != NULL) {
                uint32_t vtbl = *(volatile uint32_t *)obj;
                CALL_THIS(FIELD(uint32_t, (void *)vtbl, 0), obj, 1);
                return;
            }
        } else {
            next->prev = ref->prev;
            volatile SharedRef *prev = ref->prev;
            prev->next = ref->next;
        }
    }
}

/* empties dst and joins it to src's ring */
static void Ref_Assign(uint32_t dst, uint32_t src)
{
    if (dst == src)
        return;
    VCALL(dst, 4);
    SharedRef *to = (SharedRef *)dst;
    SharedRef *ref = (SharedRef *)src;
    if (ref->next != NULL) {
        to->next = ref;
        to->prev = ref->prev;
        ref->prev->next = to;
        ref->prev = to;
    }
    to->obj = ref->obj;
}

/* vector<16-byte element>::insert(pos, n, const &value): fill-insert of n copies */
GAME_FN(0x41ea20, THISCALL, void, Vector_InsertCardViews, (uint32_t self, uint32_t pos, uint32_t count, uint32_t value)) {
    uint32_t last = FIELD(uint32_t, self, 8);
    if (count <= (uint32_t)(((int32_t)(FIELD(uint32_t, self, 0xc) - last)) >> 4)) {
        if (count <= (uint32_t)(((int32_t)(last - pos)) >> 4)) {
            if (count != 0) {
                /* move the last count elements past the end first, they are rewritten below */
                uint32_t dst = last;
                uint32_t src = last - count * 16;
                while (src != last) {
                    CALL(SharedRef_CopyCardView, dst, src);
                    dst += 16;
                    src += 16;
                }
                uint32_t back = FIELD(uint32_t, self, 8);
                uint32_t from = back - count * 16;
                while (pos != from) {
                    from -= 16;
                    back -= 16;
                    Ref_Assign(back, from);
                }
                uint32_t p = pos;
                uint32_t stop = pos + count * 16;
                while (p != stop) {
                    Ref_Assign(p, value);
                    p += 16;
                }
                FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 8) + count * 16;
            }
            return;
        } else {
            /* the tail after pos is shorter than count: move it to the end, fill the rest from value */
            uint32_t dst = pos + count * 16;
            uint32_t p = pos;
            while (p != last) {
                CALL(SharedRef_CopyCardView, dst, p);
                dst += 16;
                p += 16;
            }
            uint32_t fill = FIELD(uint32_t, self, 8);
            uint32_t remaining = count - (uint32_t)(((int32_t)(fill - pos)) >> 4);
            while (remaining != 0) {
                CALL(SharedRef_CopyCardView, fill, value);
                fill += 16;
                remaining--;
            }
            uint32_t stop = FIELD(uint32_t, self, 8);
            p = pos;
            while (p != stop) {
                CALL(SharedRef_Assign, p, value);
                p += 16;
            }
            FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 8) + count * 16;
            return;
        }
    } else {
        Vector *vector = (Vector *)self;
        /* not enough spare room: build the new contents in a fresh buffer */
        SharedRef *old_end = (SharedRef *)last;
        SharedRef *first = (SharedRef *)vector->first;
        uint32_t grown = count;
        if (first != NULL && count < (uint32_t)(old_end - first))
            grown = old_end - first;
        uint32_t size = first == NULL ? 0 : old_end - first;
        uint32_t total = grown + size;
        int32_t room = (int32_t)total;
        if (room < 0)
            room = 0;
        SharedRef *fresh = (SharedRef *)CALL(Mem_Alloc, (uint32_t)room * sizeof(SharedRef));

        SharedRef *dst = fresh;
        for (SharedRef *src = (SharedRef *)vector->first; src != (SharedRef *)pos; src++)
            CALL(SharedRef_CopyCardView, dst++, src);
        SharedRef *tail = dst;
        for (uint32_t left = count; left != 0; left--)
            CALL(SharedRef_CopyCardView, tail++, value);
        dst += count;
        SharedRef *old_last = (SharedRef *)vector->last;
        for (SharedRef *src = (SharedRef *)pos; src != old_last; src++)
            CALL(SharedRef_CopyCardView, dst++, src);

        old_last = (SharedRef *)vector->last;
        for (SharedRef *src = (SharedRef *)vector->first; src != old_last; src++)
            VCALL(src, 0, 0);
        CALL(Mem_Free, vector->first);

        first = (SharedRef *)vector->first;
        vector->end = (uint8_t *)(fresh + total);
        if (first != NULL) {
            vector->first = (uint8_t *)fresh;
            vector->last = (uint8_t *)(fresh + ((uint32_t)((SharedRef *)vector->last - first) + count));
            return;
        }
        vector->first = (uint8_t *)fresh;
        vector->last = (uint8_t *)(fresh + count);
    }
}

/* a signed pointer difference in 16-byte elements */
static uint32_t Diff16(uint32_t diff) {
    uint32_t count = diff >> 4;
    if (diff & 0x80000000u) count |= 0xF0000000u;
    return count;
}

/* inserts a 16-byte element at pos into a vector, growing it if full, and returns the inserted slot */
GAME_FN(0x422170, THISCALL, void *, Vector_InsertLanGame, (Vector *self, uint8_t *pos, uint8_t *val)) {
    uint32_t first = (uint32_t)self->first;
    uint32_t last = (uint32_t)self->last;
    uint32_t capEnd = (uint32_t)self->end;
    uint32_t index = Diff16((uint32_t)pos - first);
    uint32_t freeSlots = Diff16(capEnd - last);

    if (freeSlots >= 1u) {
        uint32_t toEnd = Diff16(last - (uint32_t)pos);
        if (toEnd == 0u) {
            CALL(Vector_CopyLanGames, pos, (uint8_t *)last, (uint8_t *)((uint32_t)pos + 0x10u));
            uint32_t tailEnd = (uint32_t)self->last;
            uint32_t tail = Diff16(tailEnd - (uint32_t)pos);
            CALL(Vector_FillLanGames, (uint8_t *)tailEnd, 1u - tail, val);
            CALL(SharedRef_FillRange, pos, self->last, val);
        } else {
            CALL(Vector_CopyLanGames, (uint8_t *)(last - 0x10u), (uint8_t *)last, (uint8_t *)last);
            uint32_t tailEnd = (uint32_t)self->last;
            CALL(Vector_AssignRefsBackward, pos, (uint8_t *)(tailEnd - 0x10u), (uint8_t *)tailEnd);
            CALL(SharedRef_FillRange, pos, (uint8_t *)((uint32_t)pos + 0x10u), val);
        }
        self->last = (uint8_t *)((uint32_t)self->last + 0x10u);
        return (void *)((index << 4) + (uint32_t)self->first);
    }

    uint32_t grow;
    if (first == 0u) {
        grow = 1u;
    } else {
        uint32_t count = Diff16(last - first);
        grow = (count > 1u) ? count : 1u;
    }
    uint32_t oldCount = (first == 0u) ? 0u : Diff16(last - first);
    uint32_t total = oldCount + grow;
    uint32_t allocTotal = (total & 0x80000000u) ? 0u : total;

    uint8_t *newFirst = (uint8_t *)CALL(Mem_Alloc, allocTotal << 4);
    uint8_t *dst = newFirst;
    uint32_t src = (uint32_t)self->first;
    while (src != (uint32_t)pos) {
        CALL(SharedRef_CopyLanGame, dst, (uint8_t *)src);
        src += 0x10u;
        dst += 0x10;
    }
    CALL(SharedRef_CopyLanGame, dst, val);
    dst += 0x10;

    CALL(Vector_CopyLanGames, pos, self->last, dst);
    CALL(Vector_DestroyRefs, self->first, self->last);
    CALL(Mem_Free, self->first);

    self->end = (uint8_t *)((total << 4) + (uint32_t)newFirst);
    uint32_t refCount = CALL(Vector_CountRefs, self);
    self->first = newFirst;
    self->last = (uint8_t *)(((refCount + 1u) << 4) + (uint32_t)newFirst);
    return (void *)((index << 4) + (uint32_t)newFirst);
}

/* copies a range of 0x10-byte shared-ref elements and returns one past the last copied element */
GAME_FN(0x422300, STDCALL, uint32_t, Vector_CopyLanGames, (uint8_t *src, uint8_t *srcEnd, uint8_t *dst)) {
    while (src != srcEnd) {
        CALL(SharedRef_CopyLanGame, dst, src);
        src += 0x10;
        dst += 0x10;
    }
    return (uint32_t)dst;
}

/* copies count 0x10-byte shared-ref elements from val and returns the last call's result */
GAME_FN(0x422340, STDCALL, uint32_t, Vector_FillLanGames, (uint8_t *first, uint32_t count, uint8_t *val)) {
    uint32_t ret = 0;
    while (count != 0) {
        ret = CALL(SharedRef_CopyLanGame, first, val);
        first += 0x10;
        --count;
    }
    return ret;
}

/* how many whole words lie between two addresses */
static int32_t WordsBetween(const void *from, const void *to) {
    return (int32_t)((const uint8_t *)to - (const uint8_t *)from) >> 2;
}

/* the Vector of the headers with its pointers as plain addresses */
typedef struct WordVector {
    uint32_t alloc;         /* 0x00 */
    uint32_t first;         /* 0x04 */
    uint32_t last;          /* 0x08 */
    uint32_t end;           /* 0x0c */
} WordVector;

/* vector<uint32_t>::_Insert_n: make room at pos and fill it with n copies of *val */
GAME_FN(0x43c2d0, THISCALL, void, Vector_InsertN32, (WordVector *self, uint32_t *pos, uint32_t n, uint32_t *val)) {
    uint32_t *first = (uint32_t *)self->first;
    uint32_t *last = (uint32_t *)self->last;
    uint32_t *end = (uint32_t *)self->end;

    if ((uint32_t)WordsBetween(last, end) >= n) {
        if ((uint32_t)WordsBetween(pos, last) < n) {
            uint32_t *tail = pos + n;
            for (uint32_t *src = pos; src != last; src++) {
                if (tail) *tail = *src;
                tail++;
            }
            uint32_t *fill = (uint32_t *)self->last;
            for (uint32_t count = n - (uint32_t)WordsBetween(pos, fill); count != 0; count--) {
                if (fill) *fill = *val;
                fill++;
            }
            fill = (uint32_t *)self->last;
            for (uint32_t *at = pos; at != fill; at++) *at = *val;
            self->last += n * 4;
            return;
        }
        if (n != 0) {
            /* move the last n elements out of the way, then shift the rest back */
            uint32_t *tail = last;
            for (uint32_t *src = last - n; src != last; src++) {
                if (tail) *tail = *src;
                tail++;
            }
            uint32_t *fill = (uint32_t *)self->last;
            uint32_t *src = fill - n;
            while (pos != src) *--fill = *--src;
            uint32_t *stop = pos + n;
            for (uint32_t *at = pos; at != stop; at++) *at = *val;
            self->last += n * 4;
        }
        return;
    }

    uint32_t grow;
    if (first != 0) {
        uint32_t size = (uint32_t)WordsBetween(first, last);
        grow = n < size ? size : n;
    } else {
        grow = n;
    }
    int32_t size = first == 0 ? 0 : WordsBetween(first, last);
    int32_t total = size + (int32_t)grow;
    int32_t alloc = total < 0 ? 0 : total;
    uint32_t *fresh = (uint32_t *)CALL(Mem_Alloc, alloc * 4);
    uint32_t *out = fresh;
    for (uint32_t *src = (uint32_t *)self->first; src != pos; src++) {
        if (out) *out = *src;
        out++;
    }
    uint32_t *fill = out;
    for (uint32_t count = n; count != 0; count--) {
        if (fill) *fill = *val;
        fill++;
    }
    uint32_t *old_last = (uint32_t *)self->last;
    uint32_t *tail = out + n;
    for (uint32_t *src = pos; src != old_last; src++) {
        if (tail) *tail = *src;
        tail++;
    }
    CALL(Mem_Free, self->first);
    self->end = (uint32_t)(fresh + total);
    uint32_t *old = (uint32_t *)self->first;
    if (old == 0) {
        self->first = (uint32_t)fresh;
        self->last = (uint32_t)(fresh + n);
        return;
    }
    self->first = (uint32_t)fresh;
    self->last = (uint32_t)(fresh + (WordsBetween(old, (void *)self->last) + (int32_t)n));
}

/* Moves the rest of the vector down over the erased part. */
GAME_FN(0x43c4e0, THISCALL, uint32_t *, Vector_EraseTail32, (Vector *self, uint32_t *dest, uint32_t *src)) {
    uint32_t *last = (uint32_t *)self->last;
    uint32_t *d = dest;
    for (uint32_t *s = src; s != last; s++) {
        *d = *s;
        d++;
    }
    self->last = (uint8_t *)d;
    return dest;
}

/* destroys every 16-byte element in a vector (calling vtable[0](0) on each), frees the buffer and clears begin/end/cap */
GAME_FN(0x43ffd0, THISCALL, void, Vector_DestroyAll, (Vector *vec)) {
    SharedRef *item = (SharedRef *)vec->first;
    SharedRef *end = (SharedRef *)vec->last;
    while (item != end) {
        CALL_THIS(*(uint32_t *)*(uint32_t *)item, item, 0);
        item++;
    }
    CALL(Mem_Free, vec->first);
    vec->first = NULL;
    vec->last = NULL;
    vec->end = NULL;
}

/* assigns one shared reference to another, written out by the compiler */
static void SharedRef_AssignInline(SharedRef *dst, SharedRef *src)
{
    VCALL(dst, 4);
    if (src->next) {
        dst->next = src;
        dst->prev = src->prev;
        src->prev->next = dst;
        src->prev = dst;
    }
    dst->obj = src->obj;
}

/* std::vector<SharedRef>::insert(pos, n, value) */
GAME_FN(0x44b2a0, THISCALL, void, Vector_InsertReplayEvents,
        (Vector *self, uint32_t pos, uint32_t n, uint32_t value)) {
    uint32_t last = FIELD(uint32_t, self, 8);
    if ((uint32_t)(((int32_t)(FIELD(uint32_t, self, 0xc) - last)) >> 4) < n) {
        /* no room: everything moves into a new buffer */
        uint32_t first = FIELD(uint32_t, self, 4);
        uint32_t grow;
        int32_t count, alloc_count;
        uint32_t block, from, fill, out, old_last, old_first;
        if (first == 0 || n >= (uint32_t)(((int32_t)(last - first)) >> 4))
            grow = n;
        else
            grow = (uint32_t)(((int32_t)(last - first)) >> 4);
        if (first == 0)
            count = (int32_t)grow;
        else
            count = (int32_t)(grow + (uint32_t)(((int32_t)(last - first)) >> 4));
        alloc_count = count;
        if (alloc_count < 0)
            alloc_count = 0;
        block = CALL(Mem_Alloc, (uint32_t)alloc_count << 4);
        out = block;
        for (from = FIELD(uint32_t, self, 4); from != pos; from += sizeof(SharedRef)) {
            CALL(SharedRef_CopyReplayEvent, out, from);
            out += sizeof(SharedRef);
        }
        fill = out;
        for (uint32_t i = n; i != 0; i--) {
            CALL(SharedRef_CopyReplayEvent, fill, value);
            fill += sizeof(SharedRef);
        }
        out = (n << 4) + out;
        old_last = FIELD(uint32_t, self, 8);
        for (from = pos; from != old_last; from += sizeof(SharedRef)) {
            CALL(SharedRef_CopyReplayEvent, out, from);
            out += sizeof(SharedRef);
        }
        old_last = FIELD(uint32_t, self, 8);
        for (from = FIELD(uint32_t, self, 4); from != old_last; from += sizeof(SharedRef))
            VCALL(from, 0, 0);
        CALL(Mem_Free, FIELD(uint32_t, self, 4));
        old_first = FIELD(uint32_t, self, 4);
        FIELD(uint32_t, self, 0xc) = (((uint32_t)count << 4) + block);
        if (old_first != 0) {
            FIELD(uint32_t, self, 4) = block;
            FIELD(uint32_t, self, 8) = (((((uint32_t)((int32_t)(FIELD(uint32_t, self, 8) - old_first) >> 4)) + n) << 4)
                                       + block);
        } else {
            FIELD(uint32_t, self, 4) = block;
            FIELD(uint32_t, self, 8) = ((n << 4) + block);
        }
        return;
    }
    if ((uint32_t)(((int32_t)(last - pos)) >> 4) < n) {
        /* the moved tail runs past the old end: copy it there, fill the rest, assign over the old tail */
        uint32_t size = n << 4;
        uint32_t from, to, tail, rest;
        to = pos + size;
        for (from = pos; from != last; from += sizeof(SharedRef)) {
            CALL(SharedRef_CopyReplayEvent, to, from);
            to += sizeof(SharedRef);
        }
        tail = FIELD(uint32_t, self, 8);
        rest = n - (uint32_t)(((int32_t)(tail - pos)) >> 4);
        do {
            CALL(SharedRef_CopyReplayEvent, tail, value);
            tail += sizeof(SharedRef);
            rest--;
        } while (rest != 0);
        tail = FIELD(uint32_t, self, 8);
        for (from = pos; from != tail; from += sizeof(SharedRef))
            CALL(SharedRef_Assign, from, value);
        FIELD(uint32_t, self, 8) = (FIELD(uint32_t, self, 8) + size);
        return;
    }
    if (n != 0) {
        /* copy the last n to the end, shift the rest up, write value into the gap */
        uint32_t size = n << 4;
        uint32_t src = last - size;
        uint32_t dst = last;
        uint32_t to, from;
        while (src != last) {
            CALL(SharedRef_CopyReplayEvent, dst, src);
            src += sizeof(SharedRef);
            dst += sizeof(SharedRef);
        }
        to = FIELD(uint32_t, self, 8);
        from = to - size;
        if (pos != from) {
            do {
                from -= sizeof(SharedRef);
                to -= sizeof(SharedRef);
                if (to != from)
                    SharedRef_AssignInline((SharedRef *)to, (SharedRef *)from);
            } while (from != pos);
        }
        uint32_t stop = pos + size;
        for (uint32_t gap = pos; gap != stop; gap += sizeof(SharedRef)) {
            if (gap != value)
                SharedRef_AssignInline((SharedRef *)gap, (SharedRef *)value);
        }
        FIELD(uint32_t, self, 8) = (FIELD(uint32_t, self, 8) + size);
    }
}

/* vector<char>::insert(pos, value): returns where the byte ended up */
GAME_FN(0x44b690, THISCALL, uint8_t *, Vector_InsertByte, (Vector *self, uint8_t *pos, uint8_t *value)) {
    uint32_t last = (uint32_t)self->last;
    uint32_t end = (uint32_t)self->end;
    uint32_t first = (uint32_t)self->first;
    uint32_t offset = (uint32_t)pos - first;

    if (end - last >= 1) {
        if (last - (uint32_t)pos >= 1) {
            CALL_THIS(AT_Vector_CopyBytes, self, last - 1, last, last);
            uint32_t src = (uint32_t)self->last - 1;
            uint32_t dst = (uint32_t)self->last;
            while ((uint32_t)pos != src) *(uint8_t *)--dst = *(uint8_t *)--src;
            for (uint32_t at = (uint32_t)pos; at != (uint32_t)pos + 1; at++) *(uint8_t *)at = *value;
        } else {
            CALL_THIS(AT_Vector_CopyBytes, self, pos, last, pos + 1);
            uint32_t grown = (uint32_t)self->last;
            CALL_THIS(AT_Vector_FillBytes, self, grown, (uint32_t)pos - grown + 1, value);
            grown = (uint32_t)self->last;
            for (uint32_t at = (uint32_t)pos; at != grown; at++) *(uint8_t *)at = *value;
        }
        self->last = (uint8_t *)((uint32_t)self->last + 1);
        return (uint8_t *)((uint32_t)self->first + offset);
    }

    uint32_t size = last - first;
    uint32_t extra = first != 0 ? (size > 1 ? size : 1) : 1;
    uint32_t room = (first != 0 ? size : 0) + extra;
    uint8_t *fresh = (uint8_t *)CALL(Mem_Alloc, (int32_t)room >= 0 ? room : 0);

    uint8_t *out = fresh;
    for (uint8_t *src = self->first; src != pos; src++) {
        CALL(Vector_ConstructByte, out, src);
        out++;
    }
    CALL(Vector_ConstructByte, out, value);
    out++;
    uint8_t *old_last = self->last;
    for (uint8_t *src = pos; src != old_last; src++) {
        CALL(Vector_ConstructByte, out, src);
        out++;
    }
    CALL(Mem_Free, self->first);

    self->end = (uint8_t *)((uint32_t)fresh + room);
    uint32_t old_first = (uint32_t)self->first;
    if (old_first == 0) {
        self->first = fresh;
        self->last = (uint8_t *)((uint32_t)fresh + 1);
        return (uint8_t *)((uint32_t)fresh + offset);
    }
    uint32_t old_size = (uint32_t)self->last - old_first;
    self->first = fresh;
    self->last = (uint8_t *)((uint32_t)fresh + old_size + 1);
    return (uint8_t *)((uint32_t)fresh + offset);
}

/* copies bytes [src, end) to dst, advancing dst even when NULL; returns the final dst */
GAME_FN(0x44b830, STDCALL, uint32_t, Vector_CopyBytes, (uint8_t *src, uint8_t *end, uint8_t *dst)) {
    uint32_t out = (uint32_t)dst;
    while (src != end) {
        if (out != 0)
            *(uint8_t *)out = *src;
        out++;
        src++;
    }
    return out;
}

/* fills count bytes at dst with *src (src is not advanced); skips the writes when dst is NULL */
GAME_FN(0x44b860, STDCALL, void, Vector_FillBytes, (uint8_t *dst, uint32_t count, const uint8_t *src)) {
    while (count != 0) {
        if (dst != NULL)
            *dst = *src;
        dst++;
        count--;
    }
}

/* copies one byte through a pointer, skipping the write if the destination is null */
GAME_FN(0x44b890, CDECLCALL, uint32_t, Vector_ConstructByte, (uint8_t *dst, uint8_t *src)) {
    if (dst != NULL)
        *dst = *src;
    return (uint32_t)dst;
}

GAME_FN(0x44c710, THISCALL, void *, Vector_Construct, (Vector *self)) {
    /* the allocator byte of a vector is the high byte of its own address */
    ORIG_STACK(uint32_t, 0) = (uint32_t)self;
    self->alloc = ORIG_STACK(uint8_t, 3);
    self->first = NULL;
    self->last = NULL;
    self->end = NULL;
    return self;
}

/* element count of a vector: (last - first) / 4, 0 when unallocated */
GAME_FN(0x44ee10, THISCALL, int32_t, Vector_Size, (Vector *self)) {
    uint8_t *first = self->first;
    if (first == NULL) {
        return 0;
    }
    return (int32_t)(self->last - first) >> 2;
}

/* copies the dword range [first, last) to dest, skipping stores while dest is 0; returns advanced dest */
GAME_FN(0x44eeb0, STDCALL, uint32_t, Vector_CopyDwordsTo, (uint32_t first, uint32_t last, uint32_t dest)) {
    if (first == last) {
        return dest;
    }
    do {
        if (dest != 0) {
            *(uint32_t *)dest = *(uint32_t *)first;
        }
        first += 4;
        dest += 4;
    } while (first != last);
    return dest;
}

/* fills count consecutive dwords starting at dst with *src, skipping NULL slots */
GAME_FN(0x44eee0, STDCALL, void, Vector_FillDwords, (uint32_t *dst, uint32_t count, uint32_t *src)) {
    if (count == 0) {
        return;
    }
    for (uint32_t i = count; i != 0; i--) {
        if (dst) {
            *dst = *src;
        }
        dst++;
    }
}

/* prepares one new vector element: marks the allocator byte and zeroes the three pointers */
GAME_FN(0x4597b0, THISCALL, void, Vector_ConstructElement, (uint8_t *element)) {
    *element = (uint8_t)((uint32_t)element >> 24);
    FIELD(uint32_t, element, 0x04) = 0;
    FIELD(uint32_t, element, 0x08) = 0;
    FIELD(uint32_t, element, 0x0c) = 0;
}

static int32_t dwords(uint32_t first, uint32_t end)
{
    return first ? (int32_t)(end - first) >> 2 : 0;
}

/* gives self as many words as other has */
static void set_end(uint32_t *self, const uint32_t *other)
{
    if (other[1] == 0) {
        self[2] = self[1];
    } else {
        int32_t count = ((int32_t)FIELD(uint32_t, other, 8) - (int32_t)FIELD(uint32_t, other, 4)) >> 2;
        FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 4) + (uint32_t)count * 4;
    }
}

/* vector<uint32_t>::operator= (word 1 is the begin, 2 the end, 3 the end of the room) */
GAME_FN(0x45b5d0, THISCALL, uint32_t, Vector_AssignDwords, (uint32_t *self, uint32_t *other))
{
    uint32_t *other_begin, *other_end, *this_begin, *source, *destination;
    uint32_t other_count, this_count;

    if (self == other)
        return (uint32_t)self;

    other_begin = (uint32_t *)other[1];
    other_count = other_begin
        ? (uint32_t)(((int32_t)FIELD(uint32_t, other, 8) - (int32_t)(uint32_t)other_begin) >> 2)
        : 0;
    this_begin = (uint32_t *)self[1];
    this_count = this_begin
        ? (uint32_t)((int32_t)(self[2] - (uint32_t)this_begin) >> 2)
        : 0;

    if (other_count <= this_count) {
        other_end = (uint32_t *)other[2];
        source = other_begin;
        destination = this_begin;
        while (source != other_end) {
            *destination = *source;
            source++;
            destination++;
        }
        set_end(self, other);
        return (uint32_t)self;
    }

    other_count = other_begin
        ? (uint32_t)((int32_t)(other[2] - (uint32_t)other_begin) >> 2)
        : 0;
    this_count = this_begin
        ? (uint32_t)((int32_t)(self[3] - (uint32_t)this_begin) >> 2)
        : 0;

    if (other_count <= this_count) {
        uint32_t current_count = this_begin
            ? (uint32_t)((int32_t)(self[2] - (uint32_t)this_begin) >> 2)
            : 0;
        uint32_t *middle = other_begin + current_count;
        source = other_begin;
        destination = this_begin;
        while (source != middle) {
            *destination = *source;
            source++;
            destination++;
        }
        other_end = (uint32_t *)other[2];
        destination = (uint32_t *)self[2];
        source = middle;
        while (source != other_end) {
            if (destination)
                *destination = *source;
            source++;
            destination++;
        }
        set_end(self, other);
        return (uint32_t)self;
    }

    CALL(Mem_Free, this_begin);
    {
        int32_t count = dwords(other[1], other[2]);
        if (count < 0)
            count = 0;
        uint32_t *new_begin = (uint32_t *)CALL(Mem_Alloc, (uint32_t)count * 4);
        self[1] = (uint32_t)new_begin;
        other_end = (uint32_t *)other[2];
        uint32_t *cursor = new_begin;
        for (source = (uint32_t *)other[1]; source != other_end; source++) {
            if (cursor)
                *cursor = *source;
            cursor++;
        }
        self[2] = (uint32_t)cursor;
        self[3] = (uint32_t)cursor;
    }
    return (uint32_t)self;
}

/* one {owned flag, pointer} entry of the vector, passed and stored by value */
typedef struct OwnedRef {
    uint8_t flag;           /* 0x00 */
    void *pointer;          /* 0x04 */
} OwnedRef;
_Static_assert(sizeof(OwnedRef) == 8 && offsetof(OwnedRef, pointer) == 4, "OwnedRef");

/* Appends a flag and pointer pair that now owns the pointer. */
GAME_FN(0x45b990, THISCALL, void, Vector_PushOwned, (Vector *self, uint32_t flag, uint32_t arg)) {
    OwnedRef *pair = STACK_ARGS(OwnedRef, 0);
    CALL(Vector_InsertOwned, self, self->last, 1, pair);
    if (pair->flag != 0) {
        CALL(Mem_Free, pair->pointer);
    }
}

/* Frees the buffer and empties the vector. */
GAME_FN(0x45b9f0, THISCALL, void, Vector_Free, (Vector *self)) {
    CALL(Mem_Free, self->first);
    self->first = NULL;
    self->last = NULL;
    self->end = NULL;
}

/* number of elements in a pointer array: (end - begin) / 4, or 0 when empty */
GAME_FN(0x45bb00, THISCALL, int32_t, Vector_Capacity, (Vector *self)) {
    if (self->first == NULL) {
        return 0;
    }
    return (int32_t)(self->end - self->first) >> 2;
}

/* Compacts 8-byte {char flag; void *ptr} entries: moves [src, end) down to dst, frees the leftover tail, sets the new end */
GAME_FN(0x45bb20, THISCALL, char *, Vector_EraseOwned, (uint32_t self, char *dst, char *src)) {
    char *d = dst;
    char *s = src;
    char *end = FIELD(char *, self, 8);

    while (s != end) {
        if (d != s) {
            uint32_t d_pointer = FIELD(uint32_t, d, 4);
            uint32_t s_pointer = FIELD(uint32_t, s, 4);
            if (d_pointer == s_pointer) {
                *d = *s;
                *s = 0;
            } else {
                if (*d != 0) {
                    CALL(Mem_Free, d_pointer);
                }
                *d = *s;
                s_pointer = FIELD(uint32_t, s, 4);
                *s = 0;
                FIELD(uint32_t, d, 4) = s_pointer;
            }
        }
        s += 8;
        d += 8;
    }

    end = FIELD(char *, self, 8);
    char *tail = d;
    while (tail != end) {
        if (*tail != 0) {
            CALL(Mem_Free, FIELD(uint32_t, tail, 4));
        }
        tail += 8;
    }
    FIELD(char *, self, 8) = d;
    return dst;
}

/* Releases the pointer of every owned entry in the range. */
GAME_FN(0x45bbd0, STDCALL, void, Vector_FreeOwnedRange, (OwnedRef *entry, OwnedRef *end)) {
    for (; entry != end; entry++) {
        if (entry->flag != 0) {
            CALL(Mem_Free, entry->pointer);
        }
    }
}

/* The address of a text's user count. */
GAME_FN(0x45bc00, STDCALL, int32_t, String_UsersByte, (char *text)) {
    return (int32_t)(text - 1);
}

/* Frees the text buffer; the second argument is unused. */
GAME_FN(0x45bc10, STDCALL, uint32_t, String_FreeBuffer, (void *text, uint32_t unused)) {
    (void)unused;
    return CALL(Mem_Free, text);
}

/* std::vector<char>::_Insert_n: make room at pos and fill it with n copies of *val */
GAME_FN(0x45bc20, THISCALL, void, Vector_InsertBytes, (Vector *self, uint8_t *pos, uint32_t n, uint8_t *val)) {
    uint8_t *last = self->last;
    if (n <= (uint32_t)(self->end - last)) {
        if ((uint32_t)(last - pos) < n) {
            /* the elements after pos land past the old end, so they can be copied forwards */
            uint8_t *tail = pos + n;
            if (pos != last) {
                uint8_t *src = tail - n;
                do {
                    if (tail) *tail = *src;
                    tail++; src++;
                } while (src != last);
            }
            uint8_t *fill = self->last;
            uint32_t count = (uint32_t)(pos - fill) + n;
            while (count != 0) {
                if (fill) *fill = *val;
                fill++; count--;
            }
            fill = self->last;
            for (; pos != fill; pos++) *pos = *val;
        } else {
            if (n == 0) return;
            /* move the last n elements out of the way, then shift the rest back */
            uint8_t *tail = last;
            for (uint8_t *src = last - n; src != last; src++) {
                if (tail) *tail = *src;
                tail++;
            }
            uint8_t *fill = self->last;
            uint8_t *src = fill - n;
            while (pos != src) {
                fill--;
                *fill = src[-1];
                src--;
            }
            uint8_t *stop = pos + n;
            for (; pos != stop; pos++) *pos = *val;
        }
        self->last += n;
        return;
    }

    /* not enough room left: get a bigger buffer and move everything over */
    uint8_t *first = self->first;
    int32_t grow, total, alloc;
    if (first == 0 || (uint32_t)(last - first) <= n) grow = (int32_t)n;
    else grow = (int32_t)(last - first);
    total = (first == 0 ? 0 : (int32_t)(last - first)) + grow;
    alloc = total < 0 ? 0 : total;
    uint8_t *fresh = (uint8_t *)CALL(Mem_Alloc, alloc);
    uint8_t *out = fresh;
    for (uint8_t *src = self->first; src != pos; src++) {
        if (out) *out = *src;
        out++;
    }
    for (uint32_t count = n; count != 0; count--) {
        if (out) *out = *val;
        out++;
    }
    uint8_t *oldlast = self->last;
    if (pos != oldlast) {
        uint8_t *src = pos;
        do {
            if (out) *out = *src;
            out++; src++;
        } while (src != oldlast);
    }
    CALL(Mem_Free, self->first);
    self->end = fresh + total;
    first = self->first;
    self->first = fresh;
    if (first != 0) {
        self->last = fresh + (self->last - first) + n;
        return;
    }
    self->last = fresh + n;
}

/* move constructs [from, to) at dest, returns where the next one would go */
static OwnedPtr *Construct_Moved(OwnedPtr *dest, OwnedPtr *from, OwnedPtr *to) {
    for (; from != to; from++) {
        CALL(AutoPtr_MoveConstruct, dest, from);
        dest++;
    }
    return dest;
}

static void Construct_Repeated(OwnedPtr *dest, uint32_t count, OwnedPtr *value) {
    for (; count != 0; count--) {
        CALL(AutoPtr_MoveConstruct, dest, value);
        dest++;
    }
}

/* operator= of an OwnedPtr */
static void Assign(OwnedPtr *self, OwnedPtr *other) {
    if (self == other)
        return;
    void *held = self->ptr;
    if (held == other->ptr) {
        self->owns = other->owns;
        other->owns = 0;
        return;
    }
    if (self->owns)
        CALL(Mem_Free, held);
    self->owns = other->owns;
    void *taken = other->ptr;
    other->owns = 0;
    self->ptr = taken;
}

/* std::vector of owned pointers: insert n copies of value before pos */
GAME_FN(0x45bdf0, THISCALL, void, Vector_InsertOwned, (Vector *self, OwnedPtr *pos, uint32_t n, OwnedPtr *value)) {
    OwnedPtr *last = (OwnedPtr *)self->last;
    if ((uint32_t)((OwnedPtr *)self->end - last) < n) {
        OwnedPtr *first = (OwnedPtr *)self->first;
        uint32_t count = (uint32_t)(last - first);
        uint32_t grow = first == NULL || !(n < count) ? n : count;
        int32_t size = first == NULL ? 0 : (int32_t)count;
        int32_t total = (int32_t)grow + size;
        OwnedPtr *fresh = (OwnedPtr *)CALL(Mem_Alloc, (total < 0 ? 0 : total) * sizeof(OwnedPtr));

        OwnedPtr *gap = Construct_Moved(fresh, (OwnedPtr *)self->first, pos);
        Construct_Repeated(gap, n, value);
        Construct_Moved(gap + n, pos, (OwnedPtr *)self->last);

        OwnedPtr *stop = (OwnedPtr *)self->last;
        for (OwnedPtr *old = (OwnedPtr *)self->first; old != stop; old++)
            CALL(ThreadTable_FreeSlot, old);
        CALL(Mem_Free, self->first);

        self->end = (uint8_t *)(fresh + total);
        OwnedPtr *old_first = (OwnedPtr *)self->first;
        if (old_first == NULL) {
            self->first = (uint8_t *)fresh;
            self->last = (uint8_t *)(fresh + n);
            return;
        }
        int32_t new_size = (int32_t)((OwnedPtr *)self->last - old_first) + (int32_t)n;
        self->first = (uint8_t *)fresh;
        self->last = (uint8_t *)(fresh + new_size);
        return;
    }
    if ((uint32_t)(last - pos) < n) {
        /* the copies reach past the end */
        Construct_Moved(pos + n, pos, last);
        OwnedPtr *end = (OwnedPtr *)self->last;
        Construct_Repeated(end, n - (uint32_t)(end - pos), value);
        OwnedPtr *stop = (OwnedPtr *)self->last;
        for (OwnedPtr *place = pos; place != stop; place++)
            CALL(AutoPtr_TakeBytes, place, value);
    } else {
        if (n == 0)
            return;
        Construct_Moved(last, last - n, last);
        OwnedPtr *to = (OwnedPtr *)self->last;
        OwnedPtr *from = to - n;
        while (from != pos) {
            from--;
            to--;
            CALL(AutoPtr_TakeBytes, to, from);
        }
        OwnedPtr *stop = pos + n;
        for (OwnedPtr *place = pos; place != stop; place++)
            Assign(place, value);
    }
    self->last += n * sizeof(OwnedPtr);
}

/* Empty destroy loop for elements that need none. */
GAME_FN(0x45c9d0, STDCALL, void, Vector8_DestroyNothing, (uint32_t first, uint32_t last)) {
}

/* copies the 8-byte elements of [first, last) to dest, stepping over NULL destination slots,
 * and returns dest past the last element copied */
GAME_FN(0x45c9e0, STDCALL, uint32_t *, Vector8_CopyRange, (uint32_t *first, uint32_t *last, uint32_t *dest)) {
    while (first != last) {
        if (dest != NULL) {
            dest[0] = first[0];
            dest[1] = first[1];
        }
        first += 2;
        dest += 2;
    }
    return dest;
}

/* fill an array of 8-byte elements with copies of *src, skipping NULL slots */
GAME_FN(0x45ca20, STDCALL, void, Vector8_FillCopy, (uint32_t *dst, uint32_t count, uint32_t *src)) {
    for (; count != 0; count--) {
        if (dst) {
            dst[0] = src[0];
            dst[1] = src[1];
        }
        dst += 2;
    }
}

/* wraps number in a temporary shared reference and inserts it at the end of the vector */
GAME_FN(0x477810, THISCALL, void, Vector_PushNumberRef, (Vector *self, uint32_t number)) {
    SharedRef ref;
    ref.obj = NULL;
    ref.vtbl = (uint32_t)ADDR(NumberRef_Vtable);
    ref.prev = NULL;
    ref.next = NULL;
    CALL_THIS(GAME_VAR(uint32_t, ADDR(NumberRef_Vtable) + 0x4), &ref);
    if (number != 0) {
        ref.obj = (void *)(uintptr_t)number;
        ref.prev = &ref;
        ref.next = &ref;
    }
    CALL(Vector_InsertNumberRefs, self, self->last, 1, (uint8_t *)&ref);
    ref.vtbl = (uint32_t)ADDR(NumberRef_Vtable);
    if (ref.next != NULL) {
        if (ref.next == &ref) {
            CALL(Mem_Free, ref.obj);
            return;
        }
        ref.next->prev = ref.prev;
        ref.prev->next = ref.next;
    }
}

/* returns the number of 8-byte elements in a vector, or 0 if its data pointer is null */
GAME_FN(0x477940, THISCALL, int32_t, Vector8_GetCount, (Vector *self)) {
    if (self->first == NULL) {
        return 0;
    }
    return (int32_t)(self->last - self->first) >> 3;
}

/* copy constructor for a vector of 16-byte shared references */
GAME_FN(0x477960, THISCALL, Vector *, Vector_ConstructTileCopy, (Vector *self, Vector *src)) {
    int32_t count;
    uint8_t *dst;
    uint8_t *src_elem;
    uint8_t *src_end;

    self->alloc = src->alloc;
    count = src->first != NULL ? (int32_t)(src->last - src->first) >> 4 : 0;
    if (count < 0) count = 0;
    dst = (uint8_t *)CALL(Mem_Alloc, count << 4);
    self->first = dst;
    src_end = src->last;
    src_elem = src->first;
    for (; src_elem != src_end; src_elem += 0x10) {
        CALL(SharedRef_CopyTile, dst, src_elem);
        dst += 0x10;
    }
    self->last = dst;
    self->end = dst;
    return self;
}

/* calls a thiscall callback once per element: this = start, start+stride, ... for count elements */
GAME_FN(0x477e40, STDCALL, uint32_t, Array_CallEach, (uint32_t start, uint32_t stride, int32_t count, uint32_t fn)) {
    uint32_t eax = (uint32_t)count - 1;
    uint32_t n;
    if ((int32_t)eax < 0) {
        return eax;
    }
    n = eax + 1;
    do {
        eax = CALL_THIS(fn, start, 0);
        start += stride;
        n--;
    } while (n != 0);
    return eax;
}

/* vector erase for elements that are SharedRefs: unlinks and destroys [first, last),
 * moves the tail down and pulls the end pointer back; returns first */
GAME_FN(0x477ea0, THISCALL, uint32_t, Vector_EraseRefs, (Vector *self, SharedRef *first, SharedRef *last)) {
    SharedRef *end = (SharedRef *)self->last;
    SharedRef *dst = first;
    SharedRef *src = last;
    if (src != end) {
        do {
            if (dst != src) {
                VCALL(dst, 4);
                if (src->next) {
                    dst->next = src;
                    dst->prev = src->prev;
                    src->prev->next = dst;
                    src->prev = dst;
                }
                dst->obj = src->obj;
            }
            dst++;
            src++;
        } while (src != end);
    }
    end = (SharedRef *)self->last;
    for (SharedRef *p = dst; p != end; p++)
        VCALL(p, 0, 0);
    self->last = (uint8_t *)dst;
    return (uint32_t)first;
}

/* returns the element count of a vector whose begin/end pointers are 8 bytes apart per element */
GAME_FN(0x477f40, THISCALL, int32_t, Vector8_GetCapacity, (Vector *self)) {
    if (self->first == NULL) {
        return 0;
    }
    return (int32_t)(self->end - self->first) >> 3;
}

/* copies a range of 8-byte elements into a destination buffer, returning the end of the destination */
GAME_FN(0x477f60, STDCALL, uint32_t, Vector8_MoveConstructRange, (uint32_t begin, uint32_t end, uint32_t dst)) {
    if (begin == end) {
        return dst;
    }

    uint32_t cur = begin;
    uint32_t out = dst;
    do {
        CALL(AutoPtr_MoveConstruct, out, cur);
        cur += 8;
        out += 8;
    } while (cur != end);

    return out;
}

/* vector-style insert of one 16-byte element at pos, growing the buffer when full; returns pointer to inserted slot */
GAME_FN(0x477fa0, THISCALL, uint32_t, Vector_InsertArrayRef, (Vector *self, uint32_t pos, uint32_t val)) {
    uint32_t first = (uint32_t)self->first;
    uint32_t last = (uint32_t)self->last;
    uint32_t capacity = (uint32_t)self->end;
    int32_t idx = ((int32_t)(pos - first)) >> 4;

    if ((uint32_t)(((int32_t)(capacity - last)) >> 4) >= 1) {
        if ((uint32_t)(((int32_t)(last - pos)) >> 4) < 1) {
            /* pos sits at or past the last element: move the tail up and fill the gap before the new end */
            CALL(Vector_CopyArrayRefs, pos, last, pos + 0x10);
            uint32_t newLast = (uint32_t)self->last;
            CALL(Vector_FillArrayRefs, newLast, 1 - (((int32_t)(newLast - pos)) >> 4), val);
            CALL(SharedRef_FillRange, pos, self->last, val);
        } else {
            /* shift everything from pos to the end up by one slot */
            CALL(Vector_CopyArrayRefs, last - 0x10, last, last);
            uint32_t newLast = (uint32_t)self->last;
            CALL(Vector_AssignRefsBackward, pos, newLast - 0x10, newLast);
            CALL(SharedRef_FillRange, pos, pos + 0x10, val);
        }
        self->last = self->last + 0x10;
        return ((uint32_t)idx << 4) + (uint32_t)self->first;
    }

    uint32_t extra;
    if (first == 0 || (extra = (uint32_t)(((int32_t)(last - first)) >> 4)) <= 1) {
        extra = 1;
    }
    int32_t count = (first == 0) ? 0 : (((int32_t)(last - first)) >> 4);
    int32_t total = count + (int32_t)extra;
    int32_t bytes = (total < 0) ? 0 : total;

    uint32_t newFirst = CALL(Mem_Alloc, (uint32_t)bytes << 4);
    uint32_t out = newFirst;
    for (uint32_t src = (uint32_t)self->first; src != pos; src += 0x10) {
        CALL(SharedRef_CopyArray, out, src);
        out += 0x10;
    }
    CALL(SharedRef_CopyArray, out, val);
    out += 0x10;
    CALL(Vector_CopyArrayRefs, pos, (uint32_t)self->last, out);
    CALL(Vector_DestroyRefs, self->first, self->last);
    CALL(Mem_Free, (uint32_t)self->first);
    self->end = (uint8_t *)((uint32_t)total << 4) + newFirst;
    uint32_t refs = CALL(Vector_CountRefs, self);
    self->first = (uint8_t *)newFirst;
    self->last = (uint8_t *)(((uint32_t)refs + 1) << 4) + newFirst;
    return ((uint32_t)idx << 4) + newFirst;
}

/* copy-construct/assign 16-byte elements from [first,last) to dest; returns the dest end */
GAME_FN(0x478130, STDCALL, uint32_t, Vector_CopyArrayRefs, (uint32_t first, uint32_t last, uint32_t dest)) {
    if (first == last) {
        return dest;
    }
    do {
        CALL(SharedRef_CopyArray, dest, first);
        first += 0x10;
        dest += 0x10;
    } while (first != last);
    return dest;
}

/* SharedRef::operator=, written out in place */
static void AssignRef(SharedRef *self, SharedRef *other)
{
    if (self == other)
        return;
    VCALL(self, 4);
    if (other->next) {
        self->next = other;
        self->prev = other->prev;
        other->prev->next = self;
        other->prev = self;
    }
    self->obj = other->obj;
}

/* vector<SharedRef-like, 16 bytes>::insert(pos, n, value) fill-insert */
GAME_FN(0x478170, THISCALL, void, Vector_InsertBadgeRefs, (Vector *self, SharedRef *pos, uint32_t count, SharedRef *value)) {
    SharedRef *last = (SharedRef *)self->last;

    if ((uint32_t)((SharedRef *)self->end - last) >= count) {
        if ((uint32_t)(last - pos) >= count) {
            if (count == 0)
                return;
            SharedRef *source = last - count;
            SharedRef *out = last;
            while (source != last)
                CALL(SharedRef_CopyBadge, out++, source++);

            out = (SharedRef *)self->last;
            source = out - count;
            while (pos != source)
                AssignRef(--out, --source);

            for (SharedRef *item = pos; item != pos + count; item++)
                AssignRef(item, value);
            self->last = (uint8_t *)((SharedRef *)self->last + count);
        } else {
            SharedRef *out = pos + count;
            for (SharedRef *item = pos; item != last; item++)
                CALL(SharedRef_CopyBadge, out++, item);

            SharedRef *end = (SharedRef *)self->last;
            for (uint32_t left = count - (uint32_t)(end - pos); left != 0; left--)
                CALL(SharedRef_CopyBadge, end++, value);

            end = (SharedRef *)self->last;
            for (SharedRef *item = pos; item != end; item++)
                CALL(SharedRef_Assign, item, value);
            self->last = (uint8_t *)((SharedRef *)self->last + count);
        }
        return;
    }

    uint32_t grow = count;
    if (self->first) {
        uint32_t size = last - (SharedRef *)self->first;
        if (count < size)
            grow = size;
    }
    int32_t old_size = self->first ? (int32_t)(last - (SharedRef *)self->first) : 0;
    int32_t room = grow + old_size;
    SharedRef *grown = (SharedRef *)CALL(Mem_Alloc, (uint32_t)(room < 0 ? 0 : room) * sizeof(SharedRef));

    SharedRef *out = grown;
    for (SharedRef *item = (SharedRef *)self->first; item != pos; item++)
        CALL(SharedRef_CopyBadge, out++, item);

    SharedRef *fill = out;
    for (uint32_t left = count; left != 0; left--)
        CALL(SharedRef_CopyBadge, fill++, value);
    out += count;

    SharedRef *end = (SharedRef *)self->last;
    for (SharedRef *item = pos; item != end; item++)
        CALL(SharedRef_CopyBadge, out++, item);

    end = (SharedRef *)self->last;
    for (SharedRef *item = (SharedRef *)self->first; item != end; item++)
        VCALL(item, 0, 0);
    CALL(Mem_Free, FIELD(uint32_t, self, 4));

    SharedRef *first = (SharedRef *)self->first;
    self->end = (uint8_t *)(grown + room);
    if (first) {
        uint32_t size = (SharedRef *)self->last - first;
        self->first = (uint8_t *)grown;
        self->last = (uint8_t *)grown + ((size + count) << 4);
        return;
    }
    self->first = (uint8_t *)grown;
    self->last = (uint8_t *)(grown + count);
}

/* calls the deleting-destructor-style virtual (vtable[0], arg 0) on each 16-byte element in [first, last) */
GAME_FN(0x478450, STDCALL, void, Vector_DestroyRefs, (uint8_t *first, uint8_t *last)) {
    for (; first != last; first += 0x10) {
        CALL_THIS(((uint32_t *)*(uint32_t *)first)[0], first, 0);
    }
}

/* vector<16-byte ref element>::insert(pos, const value&): returns a pointer to the inserted element */
GAME_FN(0x4784a0, THISCALL, uint32_t, Vector_InsertTileRef, (Vector *self, uint8_t *pos, SharedRef *val)) {
    uint8_t *first = self->first;
    uint8_t *last = self->last;
    int32_t index = ((int32_t)(pos - first)) >> 4;

    if ((uint32_t)(((int32_t)(self->end - last)) >> 4) >= 1) {
        if ((uint32_t)(((int32_t)(last - pos)) >> 4) >= 1) {
            /* pos sits inside the data: shift the tail one element up, then write the value at pos */
            CALL_THIS(AT_Vector_CopyTileRefs, self, last - 0x10, last, last);
            CALL(Vector_AssignRefsBackward, pos, self->last - 0x10, self->last);
            CALL(SharedRef_FillRange, pos, pos + 0x10, val);
        } else {
            /* pos is at or past the end: shift the tail one element up from pos, fill the gap, write the value */
            CALL_THIS(AT_Vector_CopyTileRefs, self, pos, last, pos + 0x10);
            uint8_t *grown_last = self->last;
            int32_t fill_count = 1 - (((int32_t)(grown_last - pos)) >> 4);
            CALL_THIS(AT_Vector_FillTileRefs, self, grown_last, (uint32_t)fill_count, val);
            CALL(SharedRef_FillRange, pos, self->last, val);
        }
        self->last = self->last + 0x10;
        return (uint32_t)(index * 0x10) + (uint32_t)self->first;
    }

    /* no room left: allocate a bigger buffer and copy everything over */
    int32_t growth;
    if (first == 0 || (uint32_t)(growth = ((int32_t)(last - first)) >> 4) <= 1) {
        growth = 1;
    }
    int32_t count = (first == 0) ? 0 : (((int32_t)(last - first)) >> 4);
    int32_t total = count + growth;
    int32_t alloc_count = total;
    if (alloc_count < 0) alloc_count = 0;
    uint8_t *buffer = (uint8_t *)CALL(Mem_Alloc, (uint32_t)(alloc_count << 4));
    uint8_t *dest = buffer;
    uint8_t *src = self->first;
    while (src != pos) {
        CALL(SharedRef_CopyTile, dest, src);
        src += 0x10;
        dest += 0x10;
    }
    CALL(SharedRef_CopyTile, dest, val);
    dest += 0x10;
    CALL_THIS(AT_Vector_CopyTileRefs, self, pos, self->last, dest);
    CALL_THIS(AT_Vector_DestroyRefs, self, self->first, self->last);
    CALL(Mem_Free, self->first);
    self->end = buffer + (total << 4);
    uint32_t kept = CALL(Vector_CountRefs, self);
    self->first = buffer;
    self->last = buffer + (kept + 1) * 0x10;
    return (uint32_t)(index * 0x10) + (uint32_t)buffer;
}

/* copies 16-byte elements from [first,last) to dest by calling a per-element copy; returns the end of dest */
GAME_FN(0x478630, STDCALL, uint32_t, Vector_CopyTileRefs, (uint8_t *first, uint8_t *last, uint8_t *dest)) {
    while (first != last) {
        CALL(SharedRef_CopyTile, dest, first);
        first += 0x10;
        dest += 0x10;
    }
    return (uint32_t)dest;
}

typedef struct ShElem ShElem;

struct ShElem {
    void *vtbl;     /* 0x00 */
    uint32_t obj;   /* 0x04 */
    ShElem *next;   /* 0x08 */
    ShElem *prev;   /* 0x0c */
};
_Static_assert(offsetof(ShElem, obj) == 4 && offsetof(ShElem, next) == 8 && offsetof(ShElem, prev) == 0xc, "ShElem");

static void ShElem_AssignInl(ShElem *dst, ShElem *src) {
    CALL_THIS(((uint32_t *)dst->vtbl)[1], dst);
    if (src->next) {
        dst->next = src;
        dst->prev = src->prev;
        src->prev->next = dst;
        src->prev = dst;
    }
    dst->obj = src->obj;
}

/* vector<ShElem>::insert(pos, count, value) with 16-byte elements */
GAME_FN(0x478670, THISCALL, void, Vector8_InsertCopies, (uint32_t *self, ShElem *pos, uint32_t count, ShElem *value)) {
    ShElem *last = (ShElem *)self[2];
    if ((uint32_t)(((int32_t)((char *)self[3] - (char *)last)) >> 4) < count) {
        /* not enough room: allocate a bigger array and rebuild it around the inserted copies */
        ShElem *first = (ShElem *)self[1];
        uint32_t grow;
        int32_t size, total, alloc;
        ShElem *buf, *dst, *src, *end;
        if (first == 0) {
            grow = count;
        } else {
            uint32_t old_size = (uint32_t)(((int32_t)((char *)last - (char *)first)) >> 4);
            grow = (count < old_size) ? old_size : count;
        }
        if (first == 0) size = 0;
        else size = ((int32_t)((char *)last - (char *)first)) >> 4;
        total = (int32_t)grow + size;
        alloc = total < 0 ? 0 : total;
        buf = (ShElem *)CALL(Mem_Alloc, (uint32_t)alloc << 4);
        dst = buf;
        for (src = (ShElem *)self[1]; src != pos; src++) {
            CALL(SharedRef_CopyArray, dst, src);
            dst++;
        }
        {
            ShElem *fill = dst;
            uint32_t left = count;
            if (left != 0) {
                while (left != 0) {
                    CALL(SharedRef_CopyArray, fill, value);
                    fill++;
                    left--;
                }
            }
        }
        dst = dst + count;
        end = (ShElem *)self[2];
        for (src = pos; src != end; src++) {
            CALL(SharedRef_CopyArray, dst, src);
            dst++;
        }
        end = (ShElem *)self[2];
        for (src = (ShElem *)self[1]; src != end; src++) {
            CALL_THIS(((uint32_t *)src->vtbl)[0], src, 0);
        }
        CALL(Mem_Free, self[1]);
        {
            uint32_t old_first = self[1];
            self[3] = ((uint32_t)total << 4) + (uint32_t)buf;
            if (old_first == 0) {
                self[1] = (uint32_t)buf;
                self[2] = (count << 4) + (uint32_t)buf;
            } else {
                self[1] = (uint32_t)buf;
                self[2] = ((uint32_t)((((int32_t)(self[2] - old_first)) >> 4) + (int32_t)count) << 4) + (uint32_t)buf;
            }
        }
        return;
    }
    if ((uint32_t)(((int32_t)((char *)last - (char *)pos)) >> 4) < count) {
        /* the inserted copies reach past the end: copy the tail up, fill the rest with value */
        uint32_t bytes = count << 4;
        ShElem *src, *dst, *end;
        uint32_t left;
        dst = (ShElem *)((char *)pos + bytes);
        for (src = pos; src != last; src++) {
            CALL(SharedRef_CopyArray, dst, src);
            dst++;
        }
        end = (ShElem *)self[2];
        left = count - (uint32_t)(((int32_t)((char *)end - (char *)pos)) >> 4);
        while (left != 0) {
            CALL(SharedRef_CopyArray, end, value);
            end++;
            left--;
        }
        end = (ShElem *)self[2];
        for (src = pos; src != end; src++) {
            CALL(SharedRef_Assign, src, value);
        }
        self[2] = self[2] + bytes;
        return;
    }
    if (count != 0) {
        /* everything fits: shift the tail up from the end, then write value into the gap */
        uint32_t bytes = count << 4;
        ShElem *src = (ShElem *)((char *)last - bytes);
        ShElem *dst = last;
        ShElem *p, *limit;
        for (p = src; p != last; p++) {
            CALL(SharedRef_CopyArray, dst, p);
            dst++;
        }
        dst = (ShElem *)self[2];
        src = (ShElem *)((char *)dst - bytes);
        while (pos != src) {
            src--;
            dst--;
            if (dst != src) ShElem_AssignInl(dst, src);
        }
        limit = (ShElem *)((char *)pos + bytes);
        for (p = pos; p != limit; p++) {
            if (p != value) ShElem_AssignInl(p, value);
        }
        self[2] = self[2] + bytes;
    }
}

/* arithmetic shift right by four: the number of 16-byte slots between two pointers */
static uint32_t Sar4(uint32_t x) {
    return (x >> 4) | ((x & 0x80000000u) ? 0xF0000000u : 0u);
}

/* inserts one 16-byte string reference at pos, growing the buffer when it is full */
GAME_FN(0x478950, THISCALL, uint32_t, Vector_InsertStringRef, (Vector *self, uint8_t *pos, uint32_t ref)) {
    uint8_t *last = self->last;
    uint8_t *first = self->first;
    uint32_t index = Sar4(pos - first);
    uint32_t spare = Sar4(self->end - last);

    if (spare >= 1) {
        uint32_t tail = Sar4(last - pos);
        if (tail >= 1) {
            /* elements follow pos: move the last one up, shift the tail back, fill the hole */
            CALL_THIS(AT_Vector_CopyStringRefs, self, last - 0x10, last, last);
            uint8_t *movedLast = self->last;
            CALL(Vector_AssignRefsBackward, pos, movedLast - 0x10, movedLast);
            CALL(SharedRef_FillRange, pos, pos + 0x10, ref);
        } else {
            /* pos at or past the end: move the tail up and fill the new slots */
            CALL_THIS(AT_Vector_CopyStringRefs, self, pos, last, pos + 0x10);
            uint8_t *newLast = self->last;
            uint32_t rest = Sar4(newLast - pos);
            CALL_THIS(AT_Vector_FillStringRefs, self, newLast, 1 - rest, ref);
            uint8_t *filledLast = self->last;
            CALL(SharedRef_FillRange, pos, filledLast, ref);
        }

        uint8_t *oldLast = self->last;
        uint8_t *oldFirst = self->first;
        self->last = oldLast + 0x10;
        return (uint32_t)(uintptr_t)(oldFirst + (index << 4));
    }

    /* full: allocate twice the room and copy everything over */
    uint32_t newCount;
    if (first != NULL) {
        uint32_t count = Sar4(last - first);
        uint32_t growth = (count > 1) ? count : 1;
        newCount = count + growth;
    } else {
        newCount = 1;
    }
    uint32_t allocCount = (newCount & 0x80000000) ? 0 : newCount;
    uint8_t *newFirst = (uint8_t *)(uintptr_t)CALL(Mem_Alloc, allocCount << 4);

    uint8_t *src = self->first;
    uint8_t *dst = newFirst;
    while (src != pos) {
        CALL(SharedRef_CopyString, dst, src);
        src += 0x10;
        dst += 0x10;
    }

    CALL(SharedRef_CopyString, dst, ref);
    dst += 0x10;

    uint8_t *tailEnd = self->last;
    CALL_THIS(AT_Vector_CopyStringRefs, self, pos, tailEnd, dst);

    uint8_t *oldFirst = self->first;
    uint8_t *oldLast = self->last;
    CALL(Vector_DestroyRefs, oldFirst, oldLast);
    CALL(Mem_Free, self->first);

    self->end = newFirst + (newCount << 4);

    uint32_t refCount = CALL(Vector_CountRefs, self);
    self->first = newFirst;
    self->last = newFirst + ((refCount + 1) << 4);

    return (uint32_t)(uintptr_t)(newFirst + (index << 4));
}

/* inserts a 16-byte shared-ref element into a vector at pos, growing the backing buffer when it is full; returns the inserted slot */
GAME_FN(0x478ae0, THISCALL, uint32_t, Vector_InsertPanelRef, (Vector *self, uint8_t *pos, void *ref)) {
    uint8_t *last = self->last;
    uint8_t *room = self->end;
    uint8_t *first = self->first;
    int32_t index = ((int32_t)pos - (int32_t)first) >> 4;
    int32_t spare = ((int32_t)room - (int32_t)last) >> 4;

    if ((uint32_t)spare >= 1) {
        int32_t after = ((int32_t)last - (int32_t)pos) >> 4;
        if ((uint32_t)after >= 1) {
            CALL_THIS(AT_Vector_CopyPanelRefs, self, last - 0x10, last, last);
            last = self->last;
            CALL(Vector_AssignRefsBackward, pos, last - 0x10, last);
            CALL(SharedRef_FillRange, pos, pos + 0x10, ref);
        } else {
            CALL_THIS(AT_Vector_CopyPanelRefs, self, pos, last, pos + 0x10);
            last = self->last;
            CALL_THIS(AT_Vector_FillPanelRefs, self, last, (uint32_t)(1 - (((int32_t)last - (int32_t)pos) >> 4)), ref);
            last = self->last;
            CALL(SharedRef_FillRange, pos, last, ref);
        }
        self->last = self->last + 0x10;
        return (uint32_t)index * 0x10 + (uint32_t)self->first;
    }

    uint32_t grow;
    int32_t count;
    int32_t newcap;
    uint32_t size;
    uint8_t *newbuf;
    uint8_t *dst;
    uint8_t *it;
    int32_t oldsize;

    if (first != 0) {
        grow = (uint32_t)(((int32_t)last - (int32_t)first) >> 4);
        if (grow <= 1) grow = 1;
    } else {
        grow = 1;
    }
    if (first != 0) {
        count = ((int32_t)last - (int32_t)first) >> 4;
    } else {
        count = 0;
    }
    count = (int32_t)((uint32_t)count + grow);
    newcap = count;
    if (count < 0) count = 0;
    size = (uint32_t)count << 4;

    newbuf = (uint8_t *)CALL(Mem_Alloc, size);
    dst = newbuf;
    it = self->first;
    while (it != pos) {
        CALL(SharedRef_CopyPanel, dst, it);
        it += 0x10;
        dst += 0x10;
    }
    CALL(SharedRef_CopyPanel, dst, ref);
    dst += 0x10;
    CALL_THIS(AT_Vector_CopyPanelRefs, self, pos, self->last, dst);
    CALL_THIS(AT_Vector_DestroyRefs, self, self->first, self->last);
    CALL(Mem_Free, self->first);
    self->end = newbuf + ((uint32_t)newcap << 4);
    oldsize = (int32_t)CALL(Vector_CountRefs, self);
    self->first = newbuf;
    self->last = newbuf + ((uint32_t)(oldsize + 1) << 4);
    return (uint32_t)index * 0x10 + (uint32_t)newbuf;
}

/* SharedRef assignment written out: the slot lets go of its object (slot 4) and joins the other's ring */
static void InsertNumberRefs_Ref_Assign(SharedRef *to, SharedRef *from) {
    VCALL(to, 4);
    if (from->next) {
        to->next = from;
        to->prev = from->prev;
        from->prev->next = to;
        from->prev = to;
    }
    to->obj = from->obj;
}

/* a Vector with its positions read as numbers, as the original's code does */
typedef struct {
    uint32_t alloc;
    uint32_t first;
    uint32_t last;
    uint32_t end;
} Elements;

/* std::vector::insert of n copies of *value at pos, for 16 byte references to numbers */
GAME_FN(0x478c70, THISCALL, void, Vector_InsertNumberRefs, (Elements *self, uint8_t *pos, uint32_t n, uint8_t *value)) {
    uint8_t *last = (uint8_t *)self->last;

    if ((uint32_t)((int32_t)(self->end - (uint32_t)last) >> 4) < n) {
        /* no room: move everything to a new block */
        uint8_t *first = (uint8_t *)self->first;
        uint32_t grow = !first || n >= (uint32_t)((last - first) >> 4) ? n : (uint32_t)((last - first) >> 4);
        uint32_t size = first ? (last - first) >> 4 : 0;
        uint32_t room = grow + size;
        uint32_t wanted = (int32_t)room < 0 ? 0 : room;
        uint8_t *memory = (uint8_t *)CALL(Mem_Alloc, wanted << 4);

        uint8_t *to = memory;
        for (uint8_t *from = (uint8_t *)self->first; from != pos; from += 16) {
            CALL(SharedRef_CopyNumber, to, from);
            to += 16;
        }
        uint8_t *slot = to;
        for (uint32_t left = n; left != 0; left--) {
            CALL(SharedRef_CopyNumber, slot, value);
            slot += 16;
        }
        to += n * 16;
        last = (uint8_t *)self->last;
        for (uint8_t *from = pos; from != last; from += 16) {
            CALL(SharedRef_CopyNumber, to, from);
            to += 16;
        }

        uint8_t *old_last = (uint8_t *)self->last;
        for (uint8_t *old = (uint8_t *)self->first; old != old_last; old += 16)
            VCALL(old, 0, 0);
        CALL(Mem_Free, self->first);
        first = (uint8_t *)self->first;
        self->end = (uint32_t)memory + room * 16;
        if (!first) {
            self->first = (uint32_t)memory;
            self->last = (uint32_t)memory + n * 16;
        } else {
            self->first = (uint32_t)memory;
            self->last = (uint32_t)memory + (((int32_t)(self->last - (uint32_t)first) >> 4) + n) * 16;
        }
        return;
    }

    if ((uint32_t)((last - pos) >> 4) < n) {
        /* what follows pos moves past the old end */
        uint32_t bytes = n * 16;
        uint8_t *to = pos + bytes;
        for (uint8_t *from = pos; from != last; from += 16) {
            CALL(SharedRef_CopyNumber, to, from);
            to += 16;
        }
        uint8_t *slot = (uint8_t *)self->last;
        for (uint32_t left = n - (uint32_t)((slot - pos) >> 4); left != 0; left--) {
            CALL(SharedRef_CopyNumber, slot, value);
            slot += 16;
        }
        uint8_t *old_last = (uint8_t *)self->last;
        for (uint8_t *at = pos; at != old_last; at += 16)
            CALL(SharedRef_Assign, at, value);
        self->last += bytes;
        return;
    }

    if (n == 0)
        return;

    uint32_t bytes = n * 16;
    uint8_t *to = last;
    for (uint8_t *from = last - bytes; from != last; from += 16) {
        CALL(SharedRef_CopyNumber, to, from);
        to += 16;
    }
    uint8_t *back = (uint8_t *)self->last;
    for (uint8_t *from = back - bytes; from != pos;) {
        from -= 16;
        back -= 16;
        if (back != from)
            InsertNumberRefs_Ref_Assign((SharedRef *)back, (SharedRef *)from);
    }
    uint8_t *limit = pos + bytes;
    for (uint8_t *at = pos; at != limit; at += 16) {
        if (at != value)
            InsertNumberRefs_Ref_Assign((SharedRef *)at, (SharedRef *)value);
    }
    self->last += bytes;
}

/* a std::vector whose elements are SharedRef tile nodes */
typedef struct RefVec {
    uint32_t alloc;    /* 0x00  the empty allocator */
    SharedRef *first;  /* 0x04 */
    SharedRef *last;   /* 0x08  one past the last element */
    SharedRef *end;    /* 0x0c  one past the room there is */
} RefVec;
_Static_assert(offsetof(RefVec, first) == 0x04 && offsetof(RefVec, last) == 0x08 && offsetof(RefVec, end) == 0x0c, "RefVec fields");

/* how many 16-byte nodes lie between two element pointers, as the vector measures distances */
static int32_t RefVec_CountBetween(const SharedRef *a, const SharedRef *b) {
    return ((int32_t)((uint32_t)a - (uint32_t)b)) >> 4;
}

/* the element assign the compiler wrote out in place: let go of what dst holds, then take over src's node */
static void SharedRef_AssignValue(SharedRef *dst, SharedRef *src) {
    CALL_THIS(*(uint32_t *)(dst->vtbl + 4), dst);
    if (src->next != 0) {
        dst->next = src;
        dst->prev = src->prev;
        SharedRef *before = src->prev;
        before->next = dst;
        src->prev = dst;
    }
    dst->obj = src->obj;
}

/* inserts count copies of value at pos into a vector of 16-byte reference nodes */
GAME_FN(0x478f50, THISCALL, void, Vector_InsertTileRefs,
        (RefVec *self, SharedRef *pos, uint32_t count, SharedRef *value))
{
    SharedRef *last = self->last;
    uint32_t freeCount = (uint32_t)RefVec_CountBetween(self->end, last);

    if (freeCount >= count) {
        uint32_t tailCount = (uint32_t)RefVec_CountBetween(last, pos);

        if (tailCount < count) {
            uint32_t bytes = count << 4;
            SharedRef *src = pos;
            SharedRef *dst = (SharedRef *)((uint32_t)pos + bytes);

            if (pos != last) {
                do {
                    CALL(SharedRef_CopyTile, dst, src);
                    src += 1;
                    dst += 1;
                } while (src != last);
            }

            SharedRef *lastNow = self->last;
            SharedRef *newValue = value;
            uint32_t tail = (uint32_t)RefVec_CountBetween(lastNow, pos);
            uint32_t remaining = count - tail;
            SharedRef *fill = lastNow;

            if (remaining != 0) {
                do {
                    CALL(SharedRef_CopyTile, fill, newValue);
                    fill += 1;
                    remaining--;
                } while (remaining != 0);
            }

            SharedRef *assignEnd = self->last;
            SharedRef *assign = pos;
            if (assign != assignEnd) {
                do {
                    CALL(SharedRef_Assign, assign, newValue);
                    assign += 1;
                } while (assign != assignEnd);
            }

            self->last = (SharedRef *)((uint32_t)self->last + bytes);
            return;
        } else {
            if (count == 0) {
                return;
            }

            uint32_t bytes = count << 4;
            SharedRef *copySrc = (SharedRef *)((uint32_t)last - bytes);
            SharedRef *copyDst = last;

            if (copySrc != last) {
                do {
                    CALL(SharedRef_CopyTile, copyDst, copySrc);
                    copySrc += 1;
                    copyDst += 1;
                } while (copySrc != last);
            }

            SharedRef *lastNow = self->last;
            SharedRef *shiftFrom = (SharedRef *)((uint32_t)lastNow - bytes);

            if (pos != shiftFrom) {
                SharedRef *shiftTo = lastNow;
                SharedRef *from = shiftFrom;
                do {
                    shiftTo -= 1;
                    from -= 1;
                    if (shiftTo != from) {
                        SharedRef_AssignValue(shiftTo, from);
                    }
                } while (from != pos);
            }

            SharedRef *slot = pos;
            SharedRef *endSlot = (SharedRef *)((uint32_t)pos + bytes);
            if (slot != endSlot) {
                SharedRef *newValue = value;
                do {
                    if (slot != newValue) {
                        SharedRef_AssignValue(slot, newValue);
                    }
                    slot += 1;
                } while (slot != endSlot);
            }

            self->last = (SharedRef *)((uint32_t)self->last + bytes);
            return;
        }
    } else {
        SharedRef *oldFirst = self->first;
        uint32_t maxCandidate;

        if (oldFirst == 0) {
            maxCandidate = count;
        } else {
            uint32_t oldSize = (uint32_t)RefVec_CountBetween(last, oldFirst);
            maxCandidate = (count < oldSize) ? oldSize : count;
        }

        uint32_t oldSizeOrZero = (oldFirst != 0) ? (uint32_t)RefVec_CountBetween(last, oldFirst) : 0;
        uint32_t rawTotal = maxCandidate + oldSizeOrZero;
        int32_t totalSigned = (int32_t)rawTotal;
        uint32_t allocCount = (totalSigned < 0) ? 0 : (uint32_t)totalSigned;

        SharedRef *newFirst = (SharedRef *)CALL(Mem_Alloc, allocCount << 4);

        SharedRef *dst = newFirst;
        SharedRef *src = self->first;
        while (src != pos) {
            CALL(SharedRef_CopyTile, dst, src);
            src += 1;
            dst += 1;
        }

        if (count != 0) {
            SharedRef *fill = dst;
            uint32_t n = count;
            do {
                CALL(SharedRef_CopyTile, fill, value);
                fill += 1;
                n--;
            } while (n != 0);
        }

        uint32_t bytes = count << 4;
        SharedRef *tailDest = (SharedRef *)((uint32_t)dst + bytes);
        SharedRef *oldLast = self->last;
        SharedRef *tailSrc = pos;

        if (tailSrc != oldLast) {
            SharedRef *write = tailDest;
            do {
                CALL(SharedRef_CopyTile, write, tailSrc);
                tailSrc += 1;
                write += 1;
            } while (tailSrc != oldLast);
        }

        SharedRef *destroyEnd = self->last;
        SharedRef *destroy = self->first;
        while (destroy != destroyEnd) {
            CALL_THIS(*(uint32_t *)(uintptr_t)destroy->vtbl, destroy, 0);
            destroy += 1;
        }

        oldFirst = self->first;
        CALL(Mem_Free, oldFirst);

        self->end = (SharedRef *)((uint32_t)newFirst + (rawTotal << 4));

        if (oldFirst == 0) {
            self->first = newFirst;
            self->last = (SharedRef *)((uint32_t)newFirst + bytes);
        } else {
            SharedRef *previousLast = self->last;
            self->first = newFirst;
            uint32_t oldSize = (uint32_t)RefVec_CountBetween(previousLast, oldFirst);
            uint32_t newLast = (uint32_t)newFirst + ((oldSize + count) << 4);
            self->last = (SharedRef *)newLast;
        }
        return;
    }
}

/* calls SharedRef_CopyArray on each 0x10-byte element of an array */
GAME_FN(0x479230, STDCALL, void, Vector_FillArrayRefs, (uint32_t base, uint32_t count, uint32_t owner)) {
    for (; count != 0; count--) {
        CALL(SharedRef_CopyArray, base, owner);
        base += 0x10;
    }
}

/* calls SharedRef_CopyTile on each 0x10-byte element of an array */
GAME_FN(0x479260, STDCALL, void, Vector_FillTileRefs, (uint32_t base, uint32_t count, uint32_t owner)) {
    for (; count != 0; count--) {
        CALL(SharedRef_CopyTile, base, owner);
        base += 0x10;
    }
}

/* copies a range of 0x10-byte shared-ref elements [begin,end) into dest, returning the end of the written range */
GAME_FN(0x479290, STDCALL, uint32_t, Vector_CopyStringRefs, (uint32_t begin, uint32_t end, uint32_t dest)) {
    for (; begin != end; begin += 0x10, dest += 0x10) {
        CALL(SharedRef_CopyString, dest, begin);
    }
    return dest;
}

/* calls SharedRef_CopyString on each 0x10-byte element of an array */
GAME_FN(0x4792d0, STDCALL, void, Vector_FillStringRefs, (uint32_t base, uint32_t count, uint32_t list)) {
    for (; count != 0; count--) {
        CALL(SharedRef_CopyString, base, list);
        base += 0x10;
    }
}

/* copies a range of 0x10-byte panel elements [src,end) into dest, returning the end of the written range */
GAME_FN(0x479300, STDCALL, uint32_t, Vector_CopyPanelRefs, (uint32_t src, uint32_t end, uint32_t dest)) {
    for (; src != end; src += 0x10, dest += 0x10) {
        CALL(SharedRef_CopyPanel, dest, src);
    }
    return dest;
}

/* calls SharedRef_CopyPanel on each 0x10-byte element of an array */
GAME_FN(0x479340, STDCALL, void, Vector_FillPanelRefs, (uint32_t base, uint32_t count, uint32_t list)) {
    for (; count != 0; count--) {
        CALL(SharedRef_CopyPanel, base, list);
        base += 0x10;
    }
}

typedef struct Entry {
    char flag;          /* 0x00 */
    uint32_t value;     /* 0x04 */
} Entry;
_Static_assert(offsetof(Entry, value) == 4, "Entry");

/* moves/merges an array of 8-byte entries into another buffer of the same length */
GAME_FN(0x479370, CDECLCALL, Entry *, Vector8_MoveArrays, (Entry *first, Entry *end, Entry *dst)) {
    for (; first != end; first++, dst++) {
        if (dst != first) {
            if (dst->value == first->value) {
                dst->flag = first->flag;
                first->flag = 0;
            } else {
                if (dst->flag != 0)
                    CALL(Mem_Free, dst->value);
                dst->flag = first->flag;
                first->flag = 0;
                dst->value = first->value;
            }
        }
    }
    return dst;
}

/* copy-assign a range of shared-ref elements from [first,last) into dest, linking each new ref into the ring; returns dest end */
GAME_FN(0x4793d0, CDECLCALL, SharedRef *, Vector_AssignRefs, (SharedRef *first, SharedRef *last, SharedRef *dest)) {
    for (; first != last; first++, dest++) {
        if (dest != first) {
            CALL_THIS(((uint32_t *)dest->vtbl)[1], dest);
            if (first->next != NULL) {
                dest->next = first;
                dest->prev = first->prev;
                first->prev->next = dest;
                first->prev = dest;
            }
            dest->obj = first->obj;
        }
    }
    return dest;
}

/* moves a tagged descriptor from src to dst and clears the source tag */
GAME_FN(0x479430, CDECLCALL, void, AutoPtr_MoveConstruct, (void *dst, void *src)) {
    if (!dst)
        return;
    FIELD(uint8_t, dst, 0) = FIELD(uint8_t, src, 0);
    FIELD(uint8_t, src, 0) = 0;
    FIELD(uint32_t, dst, 4) = FIELD(uint32_t, src, 4);
}

/* assigns a range of shared-ref elements backwards: each destination node is destroyed in place,
 * then becomes a copy of the matching source node, sharing its ring and object */
GAME_FN(0x4794a0, CDECLCALL, SharedRef *, Vector_AssignRefsBackward, (SharedRef *src_first, SharedRef *src_last, SharedRef *dst_last)) {
    SharedRef *src = src_last;
    SharedRef *dst = dst_last;

    if (src_first == src_last) {
        return dst_last;
    }

    do {
        --src;
        --dst;
        if (src == dst) {
            continue;
        }
        VCALL(dst, 4);
        if (src->next != NULL) {
            dst->next = src;
            dst->prev = src->prev;
            src->prev->next = dst;
            src->prev = dst;
        }
        dst->obj = src->obj;
    } while (src != src_first);

    return dst;
}

/* transfers ownership of the reference, releasing any existing one */
typedef struct ResourceRef ResourceRef;

struct ResourceRef {
    uint8_t flag;       /* 0x00 */
    uint32_t value;     /* 0x04 */
};
_Static_assert(offsetof(ResourceRef, flag) == 0 && offsetof(ResourceRef, value) == 4, "ResourceRef");

GAME_FN(0x479690, THISCALL, ResourceRef *, AutoPtr_TakeBytes, (ResourceRef *self, ResourceRef *other)) {
    if (self == other) {
        return self;
    }
    if (self->value != other->value) {
        if (self->flag != 0) {
            CALL(Mem_Free, self->value);
        }
        self->flag = other->flag;
        other->flag = 0;
        self->value = other->value;
        return self;
    }
    self->flag = other->flag;
    other->flag = 0;
    return self;
}

/* move-assign a range of 8-byte {flag, owner ptr} elements from [first,last) to dest; returns dest end */
GAME_FN(0x479750, CDECLCALL, char *, Vector8_MoveObjects, (char *first, char *last, char *dest)) {
    if (first == last) {
        return dest;
    }
    do {
        if (dest != first) {
            uint32_t *owner = FIELD(uint32_t *, dest, 4);
            if (owner == FIELD(uint32_t *, first, 4)) {
                *dest = *first;
                *first = 0;
            } else {
                if (*dest != 0 && owner != 0) {
                    CALL_THIS(((uint32_t *)*owner)[0], owner, 1);
                }
                *dest = *first;
                *first = 0;
                FIELD(uint32_t, dest, 4) = FIELD(uint32_t, first, 4);
            }
        }
        first += 8;
        dest += 8;
    } while (first != last);
    return dest;
}

/* pushes a shared-ref value into a vector, then removes the stack copy from its ring, freeing the object if it was alone */
GAME_FN(0x482b60, THISCALL, void, Vector_PushKeyRef, (uint32_t self, uint32_t value_vtbl, uint32_t value_obj, uint32_t value_next, uint32_t value_prev)) {
    volatile uint32_t *value = STACK_ARGS(uint32_t, 0);   /* the by-value argument, filled by the insert */
    CALL(Vector_InsertKeyRefs, self, FIELD(uint32_t, self, 8), 1, (uint32_t)value);
    uint32_t next = value[2];
    value[0] = ADDR(RegKeyRef_Vtable);
    if (next != 0) {
        if (next == (uint32_t)value) {
            uint32_t obj = value[1];
            if (obj != 0) {
                uint32_t text = FIELD(uint32_t, obj, 8);
                if (text != 0) {
                    uint32_t users = text - 1;
                    uint8_t uses = FIELD(uint8_t, users, 0);
                    if (uses == 0 || uses == 0xff) {
                        CALL(Mem_Free, users);
                    } else {
                        FIELD(uint8_t, users, 0) = (uint8_t)(uses - 1);
                    }
                }
                FIELD(uint32_t, obj, 8) = 0;
                FIELD(uint32_t, obj, 0xc) = 0;
                FIELD(uint32_t, obj, 0x10) = 0;
                CALL(Mem_Free, obj);
                return;
            }
        } else {
            FIELD(uint32_t, next, 0xc) = value[3];
            FIELD(uint32_t, value[3], 8) = value[2];
        }
    }
}

/* std::vector<SharedRef>, laid out as Visual C++ 6 kept it */
typedef struct InsertKeyRefs_RefVec InsertKeyRefs_RefVec;

struct InsertKeyRefs_RefVec {
    uint32_t pad;           /* 0x00  the allocator byte */
    SharedRef *first;       /* 0x04 */
    SharedRef *last;        /* 0x08  one past the last element */
    SharedRef *cap;         /* 0x0c  one past the room there is */
};
_Static_assert(offsetof(InsertKeyRefs_RefVec, first) == 4 && offsetof(InsertKeyRefs_RefVec, last) == 8 && offsetof(InsertKeyRefs_RefVec, cap) == 0xc, "RefVec");

/* one element assigned to another: the virtual assignment, the ring splice and the key copy */
static void InsertKeyRefs_SharedRef_AssignInline(SharedRef *dst, SharedRef *src) {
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
GAME_FN(0x482df0, THISCALL, void, Vector_InsertKeyRefs, (InsertKeyRefs_RefVec *self, SharedRef *pos, uint32_t count, SharedRef *value)) {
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
                if (dst != src) InsertKeyRefs_SharedRef_AssignInline(dst, src);
            }
            SharedRef *stop = pos + count;
            for (; pos != stop; pos++) {
                if (pos != value) InsertKeyRefs_SharedRef_AssignInline(pos, value);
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

/* copies a vector's allocator byte and leaves the array itself empty */
GAME_FN(0x486050, THISCALL, void, Vector_ConstructWithAlloc, (Vector *self, Vector *src)) {
    self->alloc = src->alloc;
    self->first = NULL;
    self->last = NULL;
    self->end = NULL;
}

/* destroys a vector of 8-byte entries (flag byte + owned pointer), frees the buffer and resets it */
GAME_FN(0x4941c0, THISCALL, void, Vector_FreeEntries, (Vector *self)) {
    uint8_t *entry = self->first;
    uint8_t *end = self->last;
    for (; entry != end; entry += 8) {
        if (*entry != 0) {
            CALL(Mem_Free, FIELD(uint32_t, entry, 4));
        }
    }
    CALL(Mem_Free, self->first);
    self->first = NULL;
    self->last = NULL;
    self->end = NULL;
}

/* resets an object's vtable and releases its owned sub-object if flagged */
GAME_FN(0x495140, THISCALL, void, OwnedArray_DestructMusic, (OwnedArray *self)) {
    void *data = self->data;
    self->vtbl = ADDR(OwnedArray_MusicVtable);
    if (data != NULL && self->owns != 0) {
        CALL(Mem_Free, data);
        self->owns = 0;
    }
    self->data = NULL;
}

/* scalar deleting destructor for an object holding an owned pointer */
GAME_FN(0x495210, THISCALL, void *, OwnedArray_DeleteMusic, (OwnedArray *self, uint32_t flags)) {
    void *data = self->data;
    self->vtbl = ADDR(OwnedArray_MusicVtable);
    if (data != NULL && self->owns != 0) {
        CALL(Mem_Free, data);
        self->owns = 0;
    }
    self->data = NULL;
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}

/* constructs a temporary in its own argument slots, then either destroys it or links it into a doubly-linked list */
GAME_FN(0x4a7a90, THISCALL, void, Vector_PushRectRef,
    (Vector *self, uint32_t a, uint32_t b, uint32_t c, uint32_t d)) {
    SharedRef *node = STACK_ARGS(SharedRef, 0);

    CALL(Vector_InsertSharedRefs, self, (SharedRef *)self->last, 1, node);

    /* what the list left in the node's ring slot: NULL means it never took the value, itself means it copied it */
    SharedRef *next = node->next;
    node->vtbl = ADDR(RectRef_Vtable);
    if (next == 0)
        return;
    if (next == node) {
        CALL(Mem_Free, node->obj);
        return;
    }
    next->prev = node->prev;
    node->prev->next = node->next;
}

/* the number of 16-byte entries between the first and end pointers, or 0 when the vector is empty */
GAME_FN(0x4a7ba0, THISCALL, int32_t, Vector_CountRectRefs, (Vector *self)) {
    if (self->first == NULL)
        return 0;
    return (int32_t)(self->end - self->first) >> 4;
}

/* Copies the refs from first up to end into the memory at to, returns one past the last one written */
GAME_FN(0x4a7bc0, STDCALL, uint32_t, Vector_CopyRectRefs, (uint32_t first, uint32_t end, uint32_t to)) {
    if (first == end)
        return to;

    uint32_t out = to;
    do {
        if (out != 0) {
            SharedRef *ref = (SharedRef *)out;
            SharedRef *source = (SharedRef *)first;
            ref->vtbl = source->vtbl;
            ref->obj = source->obj;
            ref->next = source->next;
            ref->prev = source->prev;
        }
        first += sizeof(SharedRef);
        out += sizeof(SharedRef);
    } while (first != end);
    return out;
}

typedef struct Vec16Vec {
    uint32_t field0; /* 0x00 */
    uint32_t first;  /* 0x04 */
    uint32_t last;   /* 0x08 */
    uint32_t end;    /* 0x0c */
} Vec16Vec;
_Static_assert(offsetof(Vec16Vec, first) == 4 &&
               offsetof(Vec16Vec, last) == 8 &&
               offsetof(Vec16Vec, end) == 0xc, "Vec16Vec");

/* one 16 byte element, at plain addresses */
static inline void CopyRef(uint32_t to, uint32_t from) {
    SharedRef *out = (SharedRef *)to;
    const SharedRef *in = (const SharedRef *)from;
    out->vtbl = in->vtbl;
    out->obj = in->obj;
    out->next = in->next;
    out->prev = in->prev;
}

/* std::uninitialized_copy, returns one past the last element written */
static inline uint32_t ConstructCopies(uint32_t first, uint32_t end, uint32_t to) {
    while (first != end) {
        if (to != 0)
            CopyRef(to, first);
        first += sizeof(SharedRef);
        to += sizeof(SharedRef);
    }
    return to;
}

/* std::uninitialized_fill_n */
static inline void ConstructFill(uint32_t to, uint32_t count, uint32_t value) {
    for (; count != 0; count--) {
        if (to != 0)
            CopyRef(to, value);
        to += sizeof(SharedRef);
    }
}

/* std::fill */
static inline void Fill(uint32_t first, uint32_t end, uint32_t value) {
    for (; first != end; first += sizeof(SharedRef))
        CopyRef(first, value);
}

/* std::vector<16-byte element>::insert(pos, count, value) */
GAME_FN(0x4a7c10, THISCALL, void, Vector_InsertRectRefs,
        (Vec16Vec *self, uint32_t pos, uint32_t count, uint32_t value)) {
    uint32_t last = self->last;
    int32_t spare = ((int32_t)(self->end - last)) >> 4;

    if ((uint32_t)spare >= count) {
        int32_t tail_count = ((int32_t)(last - pos)) >> 4;

        if ((uint32_t)tail_count >= count) {
            /* enough elements after pos: shift the tail right, then fill the gap at pos */
            if (count == 0)
                return;

            uint32_t bytes = count << 4;
            ConstructCopies(last - bytes, last, last);

            uint32_t tail_src = self->last - bytes;
            uint32_t tail_dst = self->last;
            while (tail_src != pos) {
                tail_src -= 16;
                tail_dst -= 16;
                CopyRef(tail_dst, tail_src);
            }

            Fill(pos, bytes + pos, value);

            self->last = self->last + bytes;
            return;
        } else {
            /* the shifted tail runs past the end, part of count fills the space there */
            uint32_t bytes = count << 4;
            ConstructCopies(pos, last, pos + bytes);

            uint32_t old_last = self->last;
            uint32_t moved = ((int32_t)(old_last - pos)) >> 4;
            ConstructFill(old_last, count - moved, value);
            Fill(pos, self->last, value);

            self->last = self->last + bytes;
            return;
        }
    } else {
        /* not enough room: allocate a bigger buffer and move everything over */
        uint32_t old_first = self->first;
        uint32_t size;
        uint32_t grow;

        if (old_first == 0) {
            size = 0;
            grow = count;
        } else {
            size = ((int32_t)(last - old_first)) >> 4;
            grow = (count < size) ? size : count;
        }

        uint32_t room = size + grow;
        uint32_t alloc_count = ((int32_t)room >= 0) ? room : 0;
        uint32_t alloc_bytes = alloc_count << 4;
        uint32_t buffer = CALL(Mem_Alloc, alloc_bytes);

        uint32_t dst = ConstructCopies(self->first, pos, buffer);
        ConstructFill(dst, count, value);

        uint32_t old_last = self->last;
        uint32_t bytes = count << 4;
        ConstructCopies(pos, old_last, dst + bytes);

        CALL(Mem_Free, self->first);

        uint32_t first_now = self->first;
        self->end = buffer + (room << 4);

        if (first_now == 0) {
            self->first = buffer;
            self->last = buffer + (count << 4);
        } else {
            uint32_t last_now = self->last;
            self->first = buffer;
            uint32_t length = (((int32_t)(last_now - first_now)) >> 4) + count;
            self->last = buffer + (length << 4);
        }
    }
}

/* std::vector<SharedRef>::insert: puts count copies of val before pos, moving nodes together with their ring links */
/* how many nodes there are from one to the other: the byte difference shifted right, sign kept */
static int32_t node_count(SharedRef *from, SharedRef *to) {
    uint32_t bytes = (uint32_t)to - (uint32_t)from;
    if (bytes & 0x80000000u)
        return (int32_t)((bytes >> 4) | 0xf0000000u);
    return (int32_t)(bytes >> 4);
}

/* copy constructs [from, stop) into the raw memory at to, gives back where that ends */
static SharedRef *construct_copies(SharedRef *to, SharedRef *from, SharedRef *stop) {
    for (; from != stop; from++, to++)
        CALL(SharedRef_ConstructCopy, to, from);
    return to;
}

/* node lets go of what it has and takes a share of other's object */
static void share(SharedRef *node, SharedRef *other) {
    if (node == other)
        return;
    VCALL(node, 4);
    if (other->next != 0) {
        node->next = other;
        node->prev = other->prev;
        other->prev->next = node;
        other->prev = node;
    }
    node->obj = other->obj;
}

/* there is room, and enough nodes after pos to take the place past the end */
static void insert_shifting(Vector *self, SharedRef *pos, uint32_t count, SharedRef *val) {
    /* the last count nodes move out to the end */
    SharedRef *old_last = (SharedRef *)self->last;
    construct_copies(old_last, old_last - count, old_last);

    /* everything else from pos on moves up */
    SharedRef *src = (SharedRef *)self->last - count;
    SharedRef *dst = (SharedRef *)self->last;
    while (src != pos) {
        src--;
        dst--;
        share(dst, src);
    }

    for (SharedRef *node = pos, *stop = pos + count; node != stop; node++)
        share(node, val);

    self->last = (uint8_t *)((SharedRef *)self->last + count);
}

/* there is room, but part of the new run goes past the end */
static void insert_past_end(Vector *self, SharedRef *pos, uint32_t count, SharedRef *val) {
    construct_copies(pos + count, pos, (SharedRef *)self->last);

    SharedRef *fill = (SharedRef *)self->last;
    for (uint32_t left = count - node_count(pos, fill); left != 0; left--)
        CALL(SharedRef_ConstructCopy, fill++, val);

    SharedRef *end = (SharedRef *)self->last;
    for (SharedRef *node = pos; node != end; node++)
        CALL(SharedRef_Assign, node, val);

    self->last = (uint8_t *)end + (count << 4);
}

/* not enough room: builds the whole thing again in a new buffer */
static void insert_growing(Vector *self, SharedRef *pos, uint32_t count, SharedRef *val) {
    SharedRef *last = (SharedRef *)self->last;
    SharedRef *first = (SharedRef *)self->first;
    uint32_t size = 0;
    if (first != 0)
        size = node_count(first, last);

    uint32_t capacity = ((first != 0 && count < size) ? size : count) + size;
    if ((int32_t)capacity < 0)
        capacity = 0;

    SharedRef *buffer = (SharedRef *)CALL(Mem_Alloc, capacity << 4);

    SharedRef *dst = construct_copies(buffer, first, pos);
    SharedRef *fill = dst;
    for (uint32_t left = count; left != 0; left--)
        CALL(SharedRef_ConstructCopy, fill++, val);
    construct_copies(dst + count, pos, (SharedRef *)self->last);

    SharedRef *node = (SharedRef *)self->first;
    SharedRef *old_end = (SharedRef *)self->last;
    for (; node != old_end; node++)
        VCALL(node, 0, 0);
    CALL(Mem_Free, first);

    self->end = (uint8_t *)(buffer + capacity);
    self->first = (uint8_t *)buffer;
    if (first != 0)
        self->last = (uint8_t *)(buffer + (node_count(first, (SharedRef *)self->last) + count));
    else
        self->last = (uint8_t *)(buffer + count);
}

GAME_FN(0x4a7f20, THISCALL, void, Vector_InsertSharedRefs,
        (Vector *self, SharedRef *pos, uint32_t count, SharedRef *val))
{
    SharedRef *last = (SharedRef *)self->last;

    if ((uint32_t)node_count(last, (SharedRef *)self->end) < count) {
        insert_growing(self, pos, count, val);
    } else if ((uint32_t)node_count(pos, last) >= count) {
        if (count != 0)
            insert_shifting(self, pos, count, val);
    } else {
        insert_past_end(self, pos, count, val);
    }
}

/* copies 16-byte blocks from [src, end) to dst, returns the end of the destination range */
GAME_FN(0x4a8200, CDECLCALL, uint32_t *, Vector_CopyRects, (uint32_t *src, uint32_t *end, uint32_t *dst)) {
    if (src == end) {
        return dst;
    }
    do {
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        src += 4;
        dst += 4;
    } while (src != end);
    return dst;
}

/* destroys each 0x10-byte element in [begin,end) via its vtable[0](0), then sets end = begin (vector clear) */
GAME_FN(0x4a9ae0, THISCALL, void, Vector_ClearSharedRefs, (uint32_t self)) {
    uint32_t begin = FIELD(uint32_t, self, 4);
    uint32_t end = FIELD(uint32_t, self, 8);
    uint32_t item;
    for (item = begin; item != end; item += 0x10)
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, item, 0), 0), item, 0);
    FIELD(uint32_t, self, 8) = begin;
}

/* Frees every string in the vector, then the vector's array, and with bit 0 of flags the object too */
typedef struct StringArray StringArray;

struct StringArray {
    uint32_t unknown0; /* 0x00 */
    uint32_t begin;    /* 0x04 */
    uint32_t end;      /* 0x08 */
    uint32_t cap;      /* 0x0c */
};
_Static_assert(offsetof(StringArray, begin) == 4 && offsetof(StringArray, end) == 8 && offsetof(StringArray, cap) == 0xc, "StringArray");

GAME_FN(0x543fc0, THISCALL, uint32_t, StringList_Delete, (StringArray *self, uint32_t flags)) {
    String *item = (String *)(uintptr_t)self->begin;
    String *end = (String *)(uintptr_t)self->end;

    for (; item != end; item++) {
        String_Free(item);
    }

    CALL(Mem_Free, self->begin);
    self->begin = 0;
    self->end = 0;
    self->cap = 0;

    if (flags & 1) {
        CALL(Mem_Free, self);
    }

    return (uint32_t)self;
}

/* vector<16-byte element>::insert(pos, const elem *val): returns pointer to inserted element */
GAME_FN(0x544190, THISCALL, uint32_t, Vector_InsertArchive, (Vector *self, uint8_t *pos, const void *value)) {
    uint8_t *first = self->first;
    uint8_t *last = self->last;
    uint8_t *capacity = self->end;
    int32_t index = ((int32_t)(pos - first)) >> 4;
    uint8_t *end;

    if ((((int32_t)(capacity - last)) >> 4) != 0) {
        if ((((int32_t)(last - pos)) >> 4) == 0) {
            /* pos is the last element: move it one slot up, then fill the hole */
            CALL(SharedRef_CopyArchiveRange, pos, last, pos + 0x10);
            end = self->last;
            CALL(SharedRef_ConstructArchives, end, 1 - (((int32_t)(end - pos)) >> 4), value);
            end = self->last;
            CALL(SharedRef_FillRange, pos, end, value);
        } else {
            /* shift the tail one slot up, then overwrite the slot at pos */
            CALL(SharedRef_CopyArchiveRange, last - 0x10, last, last);
            end = self->last;
            CALL(Vector_AssignRefsBackward, pos, end - 0x10, end);
            CALL(SharedRef_FillRange, pos, pos + 0x10, value);
        }
        self->last = self->last + 0x10;
        return (uint32_t)(index * 0x10) + (uint32_t)self->first;
    }

    /* no room left: allocate a bigger buffer and move everything over */
    uint32_t growth, size, count, alloc_count, moved;
    int32_t signed_count;
    if (first == NULL || (growth = (uint32_t)(((int32_t)(last - first)) >> 4)) <= 1) {
        growth = 1;
    }
    if (first == NULL) {
        size = 0;
    } else {
        size = (uint32_t)(((int32_t)(last - first)) >> 4);
    }
    count = size + growth;
    signed_count = (int32_t)count;
    alloc_count = (signed_count < 0) ? 0 : count;
    uint8_t *new_first = (uint8_t *)CALL(Mem_Alloc, alloc_count << 4);
    uint8_t *dst = new_first;
    for (uint8_t *src = self->first; src != pos; src += 0x10) {
        CALL(SharedRef_CopyArchive, dst, src);
        dst += 0x10;
    }
    CALL(SharedRef_CopyArchive, dst, value);
    dst += 0x10;
    CALL(SharedRef_CopyArchiveRange, pos, self->last, dst);
    CALL(Vector_DestroyRefs, self->first, self->last);
    CALL(Mem_Free, self->first);
    self->end = (count << 4) + new_first;
    moved = CALL(Vector_CountRefs, self);
    self->first = new_first;
    self->last = ((moved + 1) << 4) + new_first;
    return (uint32_t)(index * 0x10) + (uint32_t)new_first;
}

/* number of 16-byte elements between the vector's first and last pointers, 0 when empty */
GAME_FN(0x544320, THISCALL, int32_t, Vector_CountRefs, (Vector *self))
{
    uint8_t *begin = self->first;
    if (begin == NULL) {
        return 0;
    }
    return (int32_t)(self->last - begin) >> 4;
}

/* copies 16-byte elements from [first, last) to dest via per-element copy helper; returns end of dest */
GAME_FN(0x544340, STDCALL, uint32_t, SharedRef_CopyArchiveRange, (uint32_t first, uint32_t last, uint32_t dest)) {
    if (first == last) {
        return dest;
    }
    do {
        CALL(SharedRef_CopyArchive, dest, first);
        first += 0x10;
        dest += 0x10;
    } while (first != last);
    return dest;
}

/* number of devices in the vector, each element 0x14 bytes */
GAME_FN(0x548ba0, THISCALL, int32_t, DeviceVector_Count, (Vector *self)) {
    if (self->first == NULL) {
        return 0;
    }
    return (int32_t)(self->last - self->first) / 0x14;
}

typedef struct Vec20 {
    uint32_t reserved; /* 0x00 */
    uint32_t begin;    /* 0x04 */
    uint32_t end;      /* 0x08 */
    uint32_t cap;      /* 0x0c */
} Vec20;
_Static_assert(offsetof(Vec20, begin) == 0x04 && offsetof(Vec20, end) == 0x08 &&
               offsetof(Vec20, cap) == 0x0c, "Vec20");

static void Copy5Dwords(uint32_t dst, uint32_t src) {
    volatile uint32_t *d = (volatile uint32_t *)(uintptr_t)dst;
    volatile uint32_t *s = (volatile uint32_t *)(uintptr_t)src;
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
}

/* Inserts count copies of a 20-byte value at pos in a vector, growing the buffer if needed. */
GAME_FN(0x548bd0, THISCALL, uint32_t, DeviceVector_Insert,
        (Vec20 *self, uint32_t pos, uint32_t count, uint32_t value)) {
    uint32_t end0 = self->end;
    uint32_t rem_cap = (uint32_t)((int32_t)(self->cap - end0) / 20);

    if (rem_cap < count) {
        uint32_t begin0 = self->begin;
        uint32_t size = 0;
        uint32_t maxcnt;

        if (begin0 != 0) {
            size = (uint32_t)((int32_t)(end0 - begin0) / 20);
            maxcnt = (count < size) ? size : count;
        } else {
            maxcnt = count;
        }

        uint32_t raw_cap = size + maxcnt;
        uint32_t alloc_cap = ((int32_t)raw_cap < 0) ? 0u : raw_cap;
        uint32_t newbuf = CALL(Mem_Alloc, alloc_cap * 20u);

        uint32_t src = begin0;
        uint32_t dst = newbuf;
        while (src != pos) {
            if (dst != 0) Copy5Dwords(dst, src);
            src += 20u;
            dst += 20u;
        }

        uint32_t dest_start = dst;
        if (count != 0) {
            uint32_t cur = dest_start;
            uint32_t k = count;
            do {
                if (cur != 0) Copy5Dwords(cur, value);
                cur += 20u;
                k -= 1u;
            } while (k != 0);
        }

        uint32_t nbytes = count * 20u;
        uint32_t suff_dst = dest_start + nbytes;
        if (pos != end0) {
            uint32_t s = pos;
            uint32_t d = suff_dst;
            while (s != end0) {
                if (d != 0) Copy5Dwords(d, s);
                s += 20u;
                d += 20u;
            }
        }

        CALL(Mem_Free, begin0);
        self->cap = newbuf + raw_cap * 20u;

        if (begin0 == 0) {
            self->begin = newbuf;
            uint32_t newend = newbuf + count * 20u;
            self->end = newend;
            return newend;
        } else {
            uint32_t end_before = self->end;
            self->begin = newbuf;
            uint32_t size2 = (uint32_t)((int32_t)(end_before - begin0) / 20);
            uint32_t total = count + size2;
            uint32_t newend = newbuf + total * 20u;
            self->end = newend;
            return newend;
        }
    } else {
        int32_t diff = (int32_t)(end0 - pos);
        uint32_t tail = (uint32_t)(diff / 20);
        uint32_t low_product = 0x66666667u * (end0 - pos);

        if (tail < count) {
            uint32_t nbytes = count * 20u;
            if (pos != end0) {
                uint32_t d = pos + nbytes;
                uint32_t s = d - nbytes;
                while (s != end0) {
                    if (d != 0) Copy5Dwords(d, s);
                    s += 20u;
                    d += 20u;
                }
            }

            uint32_t end2 = self->end;
            uint32_t tail2 = (uint32_t)((int32_t)(end2 - pos) / 20);
            uint32_t remcnt = count - tail2;
            uint32_t cur = end2;
            if (remcnt != 0) {
                uint32_t k = remcnt;
                do {
                    if (cur != 0) Copy5Dwords(cur, value);
                    cur += 20u;
                    k -= 1u;
                } while (k != 0);
            }

            uint32_t end3 = self->end;
            uint32_t fill = pos;
            if (fill != end3) {
                do {
                    Copy5Dwords(fill, value);
                    fill += 20u;
                } while (fill != end3);
            }

            uint32_t newend = self->end + nbytes;
            self->end = newend;
            return newend;
        } else {
            if (count == 0) {
                return low_product;
            }

            uint32_t nbytes = count * 20u;
            uint32_t end4 = self->end;
            uint32_t s = end4 - nbytes;
            uint32_t d = end4;
            while (s != end4) {
                if (d != 0) Copy5Dwords(d, s);
                s += 20u;
                d += 20u;
            }

            uint32_t end5 = self->end;
            uint32_t s2 = end5 - nbytes;
            uint32_t d2 = end5;
            if (pos != s2) {
                do {
                    s2 -= 20u;
                    d2 -= 20u;
                    Copy5Dwords(d2, s2);
                } while (s2 != pos);
            }

            uint32_t fill_end = pos + nbytes;
            uint32_t cur = pos;
            if (cur != fill_end) {
                do {
                    Copy5Dwords(cur, value);
                    cur += 20u;
                } while (cur != fill_end);
            }

            self->end += nbytes;
            return cur;
        }
    }
}

/* Erase a range from a contiguous container of 20-byte elements, shifting the tail left. */
GAME_FN(0x548ed0, THISCALL, uint32_t, DeviceVector_Erase,
        (uint8_t *self, uint32_t first, uint32_t last)) {
    Vector *vector = (Vector *)self;
    uint32_t end = (uint32_t)vector->last;
    uint32_t dst = first;
    uint32_t src = last;

    for (; src != end; src += 0x14, dst += 0x14) {
        volatile uint32_t *d = (volatile uint32_t *)dst;
        const volatile uint32_t *s = (const volatile uint32_t *)src;

        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        d[3] = s[3];
        d[4] = s[4];
    }

    vector->last = (uint8_t *)dst;
    ORIG_STACK(volatile uint32_t, 0x10) = end;
    return first;
}

GAME_EMPTY_INIT(0x55d530, Vector_StaticInit1)

/* destroys the owned object if there is one */
GAME_FN(0x55d560, THISCALL, void, OwnedPtr_Destruct, (OwnedPtr *self)) {
    if (self->owns != 0 && self->ptr != 0) {
        VCALL(self->ptr, 0, 1);
    }
}

/* vector<8-byte element>::insert(pos, count, const value&) -- fill insert */
GAME_FN(0x55d580, THISCALL, void, Vector_InsertOwnedPtr, (uint32_t *self, char *pos, uint32_t count, char *value)) {
    char *end = (char *)self[2];
    if ((uint32_t)(((int32_t)self[3] - (int32_t)end) >> 3) >= count) {
        if ((uint32_t)(((int32_t)end - (int32_t)pos) >> 3) >= count) {
            if (count != 0) {
                char *dst = end;
                char *src;
                for (src = end - count * 8; src != end; src += 8) {
                    CALL(AutoPtr_MoveConstruct, dst, src);
                    dst += 8;
                }
                char *up_to = (char *)self[2];
                char *up_from = up_to - count * 8;
                if (pos != up_from) {
                    do {
                        up_from -= 8;
                        up_to -= 8;
                        CALL(OwnedPtr_MoveAssign, up_to, up_from);
                    } while (up_from != pos);
                }
                char *stop = pos + count * 8;
                for (; pos != stop; pos += 8) {
                    if (pos != value) {
                        uint32_t held = FIELD(uint32_t, pos, 4);
                        if (held == FIELD(uint32_t, value, 4)) {
                            *pos = *value;
                            *value = 0;
                        } else {
                            if (*pos != 0 && held != 0) {
                                CALL_THIS(*(uint32_t *)FIELD(uint32_t, held, 0), held, 1);
                            }
                            *pos = *value;
                            uint32_t given = FIELD(uint32_t, value, 4);
                            *value = 0;
                            FIELD(uint32_t, pos, 4) = given;
                        }
                    }
                }
                self[2] += count * 8;
            }
            return;
        }
        {
            char *dst = pos + count * 8;
            char *src;
            for (src = pos; src != end; src += 8) {
                CALL(AutoPtr_MoveConstruct, dst, src);
                dst += 8;
            }
        }
        char *fill = (char *)self[2];
        uint32_t missing = count - (((int32_t)fill - (int32_t)pos) >> 3);
        while (missing != 0) {
            CALL(AutoPtr_MoveConstruct, fill, value);
            fill += 8;
            missing--;
        }
        char *stop = (char *)self[2];
        char *src;
        for (src = pos; src != stop; src += 8) {
            CALL(OwnedPtr_MoveAssign, src, value);
        }
        self[2] = self[2] + count * 8;
        return;
    }

    uint32_t first = self[1];
    int32_t old_count;
    uint32_t room;
    if (first == 0 || (room = ((int32_t)end - (int32_t)first) >> 3, count >= room)) {
        room = count;
    }
    if (first == 0) old_count = 0;
    else old_count = ((int32_t)end - (int32_t)first) >> 3;
    int32_t total = (int32_t)room + old_count;
    int32_t alloc = total < 0 ? 0 : total;
    char *buf = (char *)CALL(Mem_Alloc, alloc * 8);
    char *out = buf;
    char *src;
    for (src = (char *)self[1]; src != pos; src += 8) {
        CALL(AutoPtr_MoveConstruct, out, src);
        out += 8;
    }
    char *fill = out;
    if (count != 0) {
        uint32_t left = count;
        do {
            CALL(AutoPtr_MoveConstruct, fill, value);
            fill += 8;
            left--;
        } while (left != 0);
    }
    char *rest = out + count * 8;
    char *copy_end = (char *)self[2];
    for (src = pos; src != copy_end; src += 8) {
        CALL(AutoPtr_MoveConstruct, rest, src);
        rest += 8;
    }
    char *destruct_end = (char *)self[2];
    for (src = (char *)self[1]; src != destruct_end; src += 8) {
        CALL(OwnedPtr_Destruct, src);
    }
    CALL(Mem_Free, self[1]);
    self[3] = (uint32_t)(buf + total * 8);
    uint32_t old_first = self[1];
    if (old_first != 0) {
        uint32_t new_count = (((int32_t)self[2] - (int32_t)old_first) >> 3) + count;
        self[1] = (uint32_t)buf;
        self[2] = (uint32_t)(buf + new_count * 8);
        return;
    }
    self[1] = (uint32_t)buf;
    self[2] = (uint32_t)(buf + count * 8);
}

/* sets a global initialization flag and registers a callback */
GAME_FN(0x55D830, THISCALL, uint32_t, StaticInit_RegisterCallback, (void *self)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}

GAME_EMPTY_INIT(0x55d860, Vector_StaticInit2)
