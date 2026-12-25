#include "../types/std.h"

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
