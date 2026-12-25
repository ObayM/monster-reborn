#include "../types/std.h"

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
