#include "../decomp.h"

typedef struct Elem Elem;
typedef struct Container Container;

struct Elem {
    uint32_t *vtbl;   /* 0x00 */
    uint32_t value;   /* 0x04 */
    Elem *next;       /* 0x08 */
    Elem *prev;       /* 0x0c */
};
_Static_assert(sizeof(Elem) == 0x10, "Elem");
_Static_assert(offsetof(Elem, value) == 0x04 && offsetof(Elem, next) == 0x08 && offsetof(Elem, prev) == 0x0c, "Elem fields");

struct Container {
    uint32_t field0;  /* 0x00 */
    Elem *begin;      /* 0x04 */
    Elem *finish;     /* 0x08 */
    Elem *endcap;     /* 0x0c */
};
_Static_assert(offsetof(Container, begin) == 0x04 && offsetof(Container, finish) == 0x08 && offsetof(Container, endcap) == 0x0c, "Container fields");

static int32_t Elem_CountBetween(const Elem *a, const Elem *b) {
    return ((int32_t)((uint32_t)a - (uint32_t)b)) >> 4;
}

static void Elem_AssignInline(Elem *dst, Elem *src) {
    CALL_THIS(dst->vtbl[1], dst);
    if (src->next != 0) {
        dst->next = src;
        dst->prev = src->prev;
        Elem *p = src->prev;
        p->next = dst;
        src->prev = dst;
    }
    dst->value = src->value;
}

/* inserts count copies of value at pos into a vector of 16-byte reference nodes */
GAME_FN(0x478f50, THISCALL, void, Vector_InsertTileRefs,
        (Container *self, Elem *pos, uint32_t count, Elem *value))
{
    Elem *finish = self->finish;
    uint32_t freeCount = (uint32_t)Elem_CountBetween(self->endcap, finish);

    if (freeCount >= count) {
        uint32_t tailCount = (uint32_t)Elem_CountBetween(finish, pos);

        if (tailCount < count) {
            uint32_t bytes = count << 4;
            Elem *src = pos;
            Elem *dst = (Elem *)((uint32_t)pos + bytes);

            if (pos != finish) {
                do {
                    CALL(SharedRef_CopyTile, dst, src);
                    src += 1;
                    dst += 1;
                } while (src != finish);
            }

            Elem *curFinish = self->finish;
            Elem *val = value;
            uint32_t tail = (uint32_t)Elem_CountBetween(curFinish, pos);
            uint32_t remaining = count - tail;
            Elem *p = curFinish;

            if (remaining != 0) {
                do {
                    CALL(SharedRef_CopyTile, p, val);
                    p += 1;
                    remaining--;
                } while (remaining != 0);
            }

            Elem *assignEnd = self->finish;
            Elem *q = pos;
            if (q != assignEnd) {
                do {
                    CALL(SharedRef_Assign, q, val);
                    q += 1;
                } while (q != assignEnd);
            }

            self->finish = (Elem *)((uint32_t)self->finish + bytes);
            return;
        } else {
            if (count == 0) {
                return;
            }

            uint32_t bytes = count << 4;
            Elem *copySrc = (Elem *)((uint32_t)finish - bytes);
            Elem *copyDst = finish;

            if (copySrc != finish) {
                do {
                    CALL(SharedRef_CopyTile, copyDst, copySrc);
                    copySrc += 1;
                    copyDst += 1;
                } while (copySrc != finish);
            }

            Elem *finishNow = self->finish;
            Elem *shiftSrc = (Elem *)((uint32_t)finishNow - bytes);

            if (pos != shiftSrc) {
                Elem *d = finishNow;
                Elem *s = shiftSrc;
                do {
                    d -= 1;
                    s -= 1;
                    if (d != s) {
                        Elem_AssignInline(d, s);
                    }
                } while (s != pos);
            }

            Elem *slot = pos;
            Elem *endSlot = (Elem *)((uint32_t)pos + bytes);
            if (slot != endSlot) {
                Elem *val = value;
                do {
                    if (slot != val) {
                        Elem_AssignInline(slot, val);
                    }
                    slot += 1;
                } while (slot != endSlot);
            }

            self->finish = (Elem *)((uint32_t)self->finish + bytes);
            return;
        }
    } else {
        Elem *oldBegin = self->begin;
        uint32_t maxCandidate;

        if (oldBegin == 0) {
            maxCandidate = count;
        } else {
            uint32_t oldSize = (uint32_t)Elem_CountBetween(finish, oldBegin);
            maxCandidate = (count < oldSize) ? oldSize : count;
        }

        uint32_t oldSizeOrZero = (oldBegin != 0) ? (uint32_t)Elem_CountBetween(finish, oldBegin) : 0;
        uint32_t rawTotal = maxCandidate + oldSizeOrZero;
        int32_t totalSigned = (int32_t)rawTotal;
        uint32_t allocCount = (totalSigned < 0) ? 0 : (uint32_t)totalSigned;

        Elem *newBuf = (Elem *)CALL(Mem_Alloc, allocCount << 4);

        Elem *dst = newBuf;
        Elem *src = self->begin;
        while (src != pos) {
            CALL(SharedRef_CopyTile, dst, src);
            src += 1;
            dst += 1;
        }

        if (count != 0) {
            Elem *fill = dst;
            uint32_t n = count;
            do {
                CALL(SharedRef_CopyTile, fill, value);
                fill += 1;
                n--;
            } while (n != 0);
        }

        uint32_t bytes = count << 4;
        Elem *tailDest = (Elem *)((uint32_t)dst + bytes);
        Elem *oldFinish = self->finish;
        Elem *tailSrc = pos;

        if (tailSrc != oldFinish) {
            Elem *write = tailDest;
            do {
                CALL(SharedRef_CopyTile, write, tailSrc);
                tailSrc += 1;
                write += 1;
            } while (tailSrc != oldFinish);
        }

        Elem *destroyEnd = self->finish;
        Elem *destroy = self->begin;
        while (destroy != destroyEnd) {
            CALL_THIS(destroy->vtbl[0], destroy, 0);
            destroy += 1;
        }

        oldBegin = self->begin;
        CALL(Mem_Free, oldBegin);

        self->endcap = (Elem *)((uint32_t)newBuf + (rawTotal << 4));

        if (oldBegin == 0) {
            self->begin = newBuf;
            self->finish = (Elem *)((uint32_t)newBuf + bytes);
        } else {
            Elem *previousFinish = self->finish;
            self->begin = newBuf;
            uint32_t oldSize = (uint32_t)Elem_CountBetween(previousFinish, oldBegin);
            uint32_t newFinish = (uint32_t)newBuf + ((oldSize + count) << 4);
            self->finish = (Elem *)newFinish;
        }
        return;
    }
}
