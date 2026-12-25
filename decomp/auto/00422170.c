#include "../decomp.h"

typedef struct Vec16_422170 Vec16_422170;
struct Vec16_422170 {
    uint32_t unknown;   /* 0x00 */
    uint8_t *begin;     /* 0x04 */
    uint8_t *end;       /* 0x08 */
    uint8_t *capEnd;    /* 0x0c */
};
_Static_assert(offsetof(Vec16_422170, begin) == 0x04 &&
               offsetof(Vec16_422170, end) == 0x08 &&
               offsetof(Vec16_422170, capEnd) == 0x0c, "Vec16_422170");

static uint32_t Sar4_u_422170(uint32_t v) {
    uint32_t r = v >> 4;
    if (v & 0x80000000u) r |= 0xF0000000u;
    return r;
}

/* inserts a 16-byte element at pos into a vector, growing it if full, and returns the inserted slot */
GAME_FN(0x422170, THISCALL, void *, Vector_InsertLanGame, (Vec16_422170 *self, uint8_t *pos, uint8_t *val)) {
    uint32_t begin = (uint32_t)self->begin;
    uint32_t end = (uint32_t)self->end;
    uint32_t capEnd = (uint32_t)self->capEnd;
    uint32_t index = Sar4_u_422170((uint32_t)pos - begin);
    uint32_t capCount = Sar4_u_422170(capEnd - end);

    if (capCount >= 1u) {
        uint32_t toEnd = Sar4_u_422170(end - (uint32_t)pos);
        if (toEnd == 0u) {
            CALL(Vector_CopyLanGames, pos, (uint8_t *)end, (uint8_t *)((uint32_t)pos + 0x10u));
            uint32_t e = (uint32_t)self->end;
            uint32_t cnt = Sar4_u_422170(e - (uint32_t)pos);
            CALL(Vector_FillLanGames, (uint8_t *)e, 1u - cnt, val);
            CALL(SharedRef_FillRange, pos, self->end, val);
        } else {
            CALL(Vector_CopyLanGames, (uint8_t *)(end - 0x10u), (uint8_t *)end, (uint8_t *)end);
            uint32_t e = (uint32_t)self->end;
            CALL(Vector_AssignRefsBackward, pos, (uint8_t *)(e - 0x10u), (uint8_t *)e);
            CALL(SharedRef_FillRange, pos, (uint8_t *)((uint32_t)pos + 0x10u), val);
        }
        self->end = (uint8_t *)((uint32_t)self->end + 0x10u);
        return (void *)((index << 4) + (uint32_t)self->begin);
    }

    uint32_t grow;
    if (begin == 0u) {
        grow = 1u;
    } else {
        uint32_t c = Sar4_u_422170(end - begin);
        grow = (c > 1u) ? c : 1u;
    }
    uint32_t oldCount = (begin == 0u) ? 0u : Sar4_u_422170(end - begin);
    uint32_t total = oldCount + grow;
    uint32_t allocTotal = (total & 0x80000000u) ? 0u : total;

    uint8_t *newBase = (uint8_t *)CALL(Mem_Alloc, allocTotal << 4);
    uint8_t *cursor = newBase;
    uint32_t p = (uint32_t)self->begin;
    while (p != (uint32_t)pos) {
        CALL(SharedRef_CopyLanGame, cursor, (uint8_t *)p);
        p += 0x10u;
        cursor += 0x10;
    }
    CALL(SharedRef_CopyLanGame, cursor, val);
    cursor += 0x10;

    CALL(Vector_CopyLanGames, pos, self->end, cursor);
    CALL(Vector_DestroyRefs, self->begin, self->end);
    CALL(Mem_Free, self->begin);

    self->capEnd = (uint8_t *)((total << 4) + (uint32_t)newBase);
    uint32_t r = CALL(Vector_CountRefs, self);
    self->begin = newBase;
    self->end = (uint8_t *)(((r + 1u) << 4) + (uint32_t)newBase);
    return (void *)((index << 4) + (uint32_t)newBase);
}
