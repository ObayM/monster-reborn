#include "../types/std.h"

/* a std::vector of shared references, 16-byte elements (MSVC layout) */
typedef struct RefVec RefVec;
struct RefVec {
    uint32_t unknown0;   /* 0x00 */
    SharedRef *first;    /* 0x04 */
    SharedRef *last;     /* 0x08 */
    SharedRef *capEnd;   /* 0x0c */
};
_Static_assert(offsetof(RefVec, first) == 4
    && offsetof(RefVec, last) == 8
    && offsetof(RefVec, capEnd) == 0xc, "RefVec");

/* copy-assignment of a shared reference, as the compiler inlined it here */
static void SharedRef_AssignInline(SharedRef *dst, SharedRef *src) {
    if (dst == src) return;
    VCALL(dst, 4);
    if (src->next != 0) {
        dst->next = src;
        dst->prev = src->prev;
        src->prev->next = dst;
        src->prev = dst;
    }
    dst->obj = src->obj;
}

/* vector insert of count copies of *val at pos */
GAME_FN(0x4430c0, THISCALL, uint32_t, Vector_InsertButtonRefs,
        (RefVec *self, SharedRef *pos, uint32_t count, SharedRef *val)) {
    uint32_t posAddr = (uint32_t)pos;
    uint32_t valAddr = (uint32_t)val;
    uint32_t lastAddr = (uint32_t)self->last;
    uint32_t freeRoom = (uint32_t)((int32_t)((uint32_t)self->capEnd - lastAddr) >> 4);

    if (freeRoom < count) {
        uint32_t firstAddr = (uint32_t)self->first;
        uint32_t oldCount;
        uint32_t grown;
        if (firstAddr != 0) {
            oldCount = (uint32_t)((int32_t)(lastAddr - firstAddr) >> 4);
            grown = (count < oldCount) ? oldCount : count;
        } else {
            oldCount = 0;
            grown = count;
        }
        uint32_t total = grown + oldCount;
        uint32_t allocCount = total;
        if ((int32_t)allocCount < 0) allocCount = 0;
        uint32_t store = CALL(Mem_Alloc, allocCount << 4);

        uint32_t dest = store;
        uint32_t src = (uint32_t)self->first;
        while (src != posAddr) {
            CALL(SharedRef_CopyButton, dest, src);
            src += 16;
            dest += 16;
        }
        uint32_t left = count;
        while (left != 0) {
            CALL(SharedRef_CopyButton, dest, valAddr);
            dest += 16;
            left--;
        }
        uint32_t tailSrc = posAddr, lastEnd = (uint32_t)self->last;
        while (tailSrc != lastEnd) {
            CALL(SharedRef_CopyButton, dest, tailSrc);
            tailSrc += 16;
            dest += 16;
        }
        uint32_t oldLast = (uint32_t)self->last;
        uint32_t elem = (uint32_t)self->first;
        while (elem != oldLast) {
            SharedRef *ref = (SharedRef *)elem;
            VCALL(ref, 0, 0);
            elem += 16;
        }
        CALL(Mem_Free, self->first);
        firstAddr = (uint32_t)self->first;

        uint32_t newLast;
        self->capEnd = (SharedRef *)(store + (total << 4));
        if (firstAddr == 0) {
            self->first = (SharedRef *)store;
            newLast = store + (count << 4);
            self->last = (SharedRef *)newLast;
            return newLast;
        } else {
            self->first = (SharedRef *)store;
            uint32_t moved = (uint32_t)((int32_t)((uint32_t)self->last - firstAddr) >> 4);
            newLast = store + ((moved + count) << 4);
            self->last = (SharedRef *)newLast;
            return newLast;
        }
    }

    uint32_t tail = (uint32_t)((int32_t)(lastAddr - posAddr) >> 4);
    if (tail >= count) {
        if (count == 0) return freeRoom;
        uint32_t bytes = count << 4;
        uint32_t src = lastAddr - bytes;
        uint32_t dest = lastAddr;
        while (src != lastAddr) {
            CALL(SharedRef_CopyButton, dest, src);
            src += 16;
            dest += 16;
        }
        uint32_t oldLast = (uint32_t)self->last;
        uint32_t moveSrc = oldLast - bytes;
        uint32_t moveDest = oldLast;
        if (posAddr != moveSrc) {
            do {
                moveSrc -= 16;
                moveDest -= 16;
                SharedRef_AssignInline((SharedRef *)moveDest, (SharedRef *)moveSrc);
            } while (moveSrc != posAddr);
        }
        uint32_t fill = posAddr;
        uint32_t fillEnd = posAddr + bytes;
        while (fill != fillEnd) {
            if (fill != valAddr) {
                SharedRef_AssignInline((SharedRef *)fill, val);
            }
            fill += 16;
        }
        uint32_t newLast = (uint32_t)self->last + bytes;
        self->last = (SharedRef *)newLast;
        return newLast;
    } else {
        uint32_t bytes = count << 4;
        if (posAddr != lastAddr) {
            uint32_t src = posAddr;
            uint32_t dest = posAddr + bytes;
            while (src != lastAddr) {
                CALL(SharedRef_CopyButton, dest, src);
                src += 16;
                dest += 16;
            }
        }
        uint32_t oldLast = (uint32_t)self->last;
        uint32_t tailCount = (uint32_t)((int32_t)(oldLast - posAddr) >> 4);
        uint32_t remaining = count - tailCount;
        uint32_t dest = oldLast;
        while (remaining != 0) {
            CALL(SharedRef_CopyButton, dest, valAddr);
            dest += 16;
            remaining--;
        }
        uint32_t fill = posAddr;
        oldLast = (uint32_t)self->last;
        while (fill != oldLast) {
            CALL(SharedRef_Assign, fill, valAddr);
            fill += 16;
        }
        uint32_t newLast = (uint32_t)self->last + bytes;
        self->last = (SharedRef *)newLast;
        return bytes;
    }
}
