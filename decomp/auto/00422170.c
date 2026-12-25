#include "../types/std.h"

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
