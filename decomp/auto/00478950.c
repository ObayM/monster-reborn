#include "../types/std.h"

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
