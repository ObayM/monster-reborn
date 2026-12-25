#include "../decomp.h"

/* element of a shared-reference vector (16 bytes) */
typedef struct RefElem RefElem;
struct RefElem {
    uint32_t *vtbl;   /* 0x00 */
    void *obj;        /* 0x04 */
    RefElem *next;    /* 0x08 */
    RefElem *prev;    /* 0x0c */
};
_Static_assert(sizeof(RefElem) == 16
    && offsetof(RefElem, vtbl) == 0
    && offsetof(RefElem, obj) == 4
    && offsetof(RefElem, next) == 8
    && offsetof(RefElem, prev) == 0xc, "RefElem");

typedef struct RefVec RefVec;
struct RefVec {
    uint32_t unknown0; /* 0x00 */
    RefElem *begin;    /* 0x04 */
    RefElem *end;      /* 0x08 */
    RefElem *capEnd;   /* 0x0c */
};
_Static_assert(offsetof(RefVec, begin) == 4
    && offsetof(RefVec, end) == 8
    && offsetof(RefVec, capEnd) == 0xc, "RefVec");

/* inline copy-assignment of a RefElem (as the compiler inlined it) */
static void RefElem_AssignInline(RefElem *dst, RefElem *src) {
    if (dst == src) return;
    CALL_THIS(dst->vtbl[1], dst);
    if (src->next != 0) {
        dst->next = src;
        dst->prev = src->prev;
        src->prev->next = dst;
        src->prev = dst;
    }
    dst->obj = src->obj;
}

/* vector insert of n copies of *val at position pos */
GAME_FN(0x4430c0, THISCALL, uint32_t, Vector_InsertButtonRefs,
        (RefVec *self, RefElem *pos, uint32_t n, RefElem *val)) {
    uint32_t posAddr = (uint32_t)pos;
    uint32_t valAddr = (uint32_t)val;
    uint32_t endAddr = (uint32_t)self->end;
    uint32_t capLeft = (uint32_t)((int32_t)((uint32_t)self->capEnd - endAddr) >> 4);

    if (capLeft < n) {
        uint32_t beginAddr = (uint32_t)self->begin;
        uint32_t oldCount;
        uint32_t maxn;
        if (beginAddr != 0) {
            oldCount = (uint32_t)((int32_t)(endAddr - beginAddr) >> 4);
            maxn = (n < oldCount) ? oldCount : n;
        } else {
            oldCount = 0;
            maxn = n;
        }
        uint32_t total = maxn + oldCount;
        uint32_t allocCount = total;
        if ((int32_t)allocCount < 0) allocCount = 0;
        uint32_t newStore = CALL(Mem_Alloc, allocCount << 4);

        uint32_t dest = newStore;
        uint32_t src = (uint32_t)self->begin;
        while (src != posAddr) {
            CALL(SharedRef_CopyButton, (RefElem *)dest, (RefElem *)src);
            src += 16;
            dest += 16;
        }
        uint32_t cnt = n;
        while (cnt != 0) {
            CALL(SharedRef_CopyButton, (RefElem *)dest, val);
            dest += 16;
            cnt--;
        }
        uint32_t src2 = posAddr, tailEnd = (uint32_t)self->end;
        while (src2 != tailEnd) {
            CALL(SharedRef_CopyButton, (RefElem *)dest, (RefElem *)src2);
            src2 += 16;
            dest += 16;
        }
        uint32_t endNow = (uint32_t)self->end;
        uint32_t p = (uint32_t)self->begin;
        while (p != endNow) {
            RefElem *e = (RefElem *)p;
            CALL_THIS(e->vtbl[0], e, 0);
            p += 16;
        }
        CALL(Mem_Free, self->begin);
        beginAddr = (uint32_t)self->begin;

        uint32_t newEnd;
        self->capEnd = (RefElem *)(newStore + (total << 4));
        if (beginAddr == 0) {
            self->begin = (RefElem *)newStore;
            newEnd = newStore + (n << 4);
            self->end = (RefElem *)newEnd;
            return newEnd;
        } else {
            self->begin = (RefElem *)newStore;
            uint32_t oc = (uint32_t)((int32_t)((uint32_t)self->end - beginAddr) >> 4);
            newEnd = newStore + ((oc + n) << 4);
            self->end = (RefElem *)newEnd;
            return newEnd;
        }
    }

    uint32_t tail = (uint32_t)((int32_t)(endAddr - posAddr) >> 4);
    if (tail >= n) {
        if (n == 0) return capLeft;
        uint32_t bytes = n << 4;
        uint32_t s = endAddr - bytes;
        uint32_t d = endAddr;
        while (s != endAddr) {
            CALL(SharedRef_CopyButton, (RefElem *)d, (RefElem *)s);
            s += 16;
            d += 16;
        }
        uint32_t oldEnd = (uint32_t)self->end;
        uint32_t s2 = oldEnd - bytes;
        uint32_t d2 = oldEnd;
        if (posAddr != s2) {
            do {
                s2 -= 16;
                d2 -= 16;
                RefElem_AssignInline((RefElem *)d2, (RefElem *)s2);
            } while (s2 != posAddr);
        }
        uint32_t cur = posAddr;
        uint32_t fillEnd = posAddr + bytes;
        while (cur != fillEnd) {
            if (cur != valAddr) {
                RefElem_AssignInline((RefElem *)cur, val);
            }
            cur += 16;
        }
        uint32_t newEnd = (uint32_t)self->end + bytes;
        self->end = (RefElem *)newEnd;
        return newEnd;
    } else {
        uint32_t bytes = n << 4;
        if (posAddr != endAddr) {
            uint32_t s = posAddr;
            uint32_t d = posAddr + bytes;
            while (s != endAddr) {
                CALL(SharedRef_CopyButton, (RefElem *)d, (RefElem *)s);
                s += 16;
                d += 16;
            }
        }
        uint32_t oldEnd = (uint32_t)self->end;
        uint32_t tail2 = (uint32_t)((int32_t)(oldEnd - posAddr) >> 4);
        uint32_t rem = n - tail2;
        uint32_t e = oldEnd;
        while (rem != 0) {
            CALL(SharedRef_CopyButton, (RefElem *)e, val);
            e += 16;
            rem--;
        }
        uint32_t cur = posAddr;
        oldEnd = (uint32_t)self->end;
        while (cur != oldEnd) {
            CALL(SharedRef_Assign, (RefElem *)cur, val);
            cur += 16;
        }
        uint32_t newEnd = (uint32_t)self->end + bytes;
        self->end = (RefElem *)newEnd;
        return bytes;
    }
}
