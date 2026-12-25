#include "../types/std.h"

/* copies a pair of vector objects (and trailing POD data) from one block of the struct to another,
   resizing/copying in place or reallocating as needed */
GAME_FN(0x47be60, THISCALL, uint32_t, JapaneseText_KeepCurrentStyle, (uint8_t *self)) {
    Vector *src = (Vector *)(self - 0x320);
    Vector *dst = (Vector *)(self - 0x390);

    /* the 0x24 bytes sitting just before each vector */
    FIELD(uint32_t, self, -0x3b4) = FIELD(uint32_t, self, -0x344);
    FIELD(uint32_t, self, -0x3b0) = FIELD(uint32_t, self, -0x340);
    FIELD(uint32_t, self, -0x3ac) = FIELD(uint32_t, self, -0x33c);
    FIELD(uint32_t, self, -0x3a8) = FIELD(uint32_t, self, -0x338);
    FIELD(uint32_t, self, -0x3a4) = FIELD(uint32_t, self, -0x334);
    FIELD(uint32_t, self, -0x3a0) = FIELD(uint32_t, self, -0x330);
    FIELD(uint32_t, self, -0x39c) = FIELD(uint32_t, self, -0x32c);
    FIELD(uint32_t, self, -0x398) = FIELD(uint32_t, self, -0x328);
    FIELD(uint32_t, self, -0x394) = FIELD(uint32_t, self, -0x324);

    if (dst != src) {
        uint32_t src_count = 0;
        uint32_t dst_count = 0;
        if (src->first)
            src_count = (uint32_t)((int32_t)(src->last - src->first) >> 2);
        if (dst->first)
            dst_count = (uint32_t)((int32_t)(dst->last - dst->first) >> 2);

        if (src_count <= dst_count) {
            uint32_t copied = CALL(Vector_CopyDwords, src->first, src->last, dst->first);
            CALL(Vector8_DestroyNothing, copied, dst->last);
            uint32_t count = CALL(Vector_Size, src);
            dst->last = dst->first + count * 4;
        } else {
            uint32_t count = CALL(Vector_Size, src);
            uint32_t room = CALL(Vector_Capacity, dst);
            if (count > room) {
                CALL(Vector8_DestroyNothing, dst->first, dst->last);
                CALL(Mem_Free, dst->first);
                uint32_t new_count = CALL(Vector_Size, src);
                if ((int32_t)new_count < 0) new_count = 0;
                uint8_t *buf = (uint8_t *)CALL(Mem_Alloc, new_count * 4);
                dst->first = buf;
                uint8_t *end = (uint8_t *)CALL(Vector_CopyDwordsTo, src->first, src->last, buf);
                dst->last = end;
                dst->end = end;
            } else {
                /* the source's first card is read before the size call, the copies read it again */
                uint8_t *src_begin = src->first;
                uint32_t old_count = CALL(Vector_Size, dst);
                uint8_t *mid = src_begin + old_count * 4;
                CALL(Vector_CopyDwords, src->first, mid, dst->first);
                CALL(Vector_CopyDwordsTo, mid, src->last, dst->last);
                uint32_t new_count = CALL(Vector_Size, src);
                dst->last = dst->first + new_count * 4;
            }
        }
    }

    CALL(Vector_AssignDwords, (uint32_t *)(self - 0x380), (uint32_t *)(self - 0x310));
    CALL(Vector_AssignDwords, (uint32_t *)(self - 0x370), (uint32_t *)(self - 0x300));

    for (int i = 0; i < 4; i++)
        FIELD(uint8_t, self, -0x360 + i) = FIELD(uint8_t, self, -0x2f0 + i);
    for (int i = 0; i < 5; i++)
        FIELD(uint32_t, self, -0x35c + 4 * i) = FIELD(uint32_t, self, -0x2ec + 4 * i);
    return FIELD(uint32_t, self, -0x2dc);
}
