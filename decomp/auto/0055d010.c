#include "../decomp.h"

typedef struct BufferList BufferList;
struct BufferList {
    uint32_t pad00; /* 0x00 */
    uint32_t p04;   /* 0x04 */
    uint32_t p08;   /* 0x08 */
    uint32_t p0c;   /* 0x0c */
    uint32_t p10;   /* 0x10 */
    uint32_t p14;   /* 0x14 */
    uint32_t p18;   /* 0x18 */
    uint32_t p1c;   /* 0x1c */
    uint32_t p20;   /* 0x20 */
    uint32_t p24;   /* 0x24 */
    uint32_t p28;   /* 0x28 */
    uint32_t p2c;   /* 0x2c */
};
_Static_assert(offsetof(BufferList, p04) == 0x04 && offsetof(BufferList, p08) == 0x08 &&
               offsetof(BufferList, p0c) == 0x0c && offsetof(BufferList, p10) == 0x10 &&
               offsetof(BufferList, p14) == 0x14 && offsetof(BufferList, p18) == 0x18 &&
               offsetof(BufferList, p1c) == 0x1c && offsetof(BufferList, p20) == 0x20 &&
               offsetof(BufferList, p24) == 0x24 && offsetof(BufferList, p28) == 0x28 &&
               offsetof(BufferList, p2c) == 0x2c, "BufferList");

/* allocates a 0xff0-byte buffer and appends it to the object's pointer array, growing the array when full */
GAME_FN(0x55d010, THISCALL, uint32_t, Deque_AddBlock, (BufferList *self)) {
    uint32_t block = CALL(Mem_Alloc, 0xff0u);

    if (self->p2c == 0) {
        self->p28 = 2;
        uint32_t map = CALL(Mem_Alloc, 8u);
        self->p24 = map;
        FIELD(uint32_t, map, 4) = block;
        uint32_t slot = self->p24 + 4;
        uint32_t end = block + 0xff0;
        uint32_t mid = block + 0x7f8;
        self->p14 = block;
        self->p04 = block;
        self->p18 = end;
        self->p08 = end;
        self->p1c = mid;
        self->p0c = mid;
        self->p20 = slot;
        self->p10 = slot;
        return slot;
    }

    {
        uint32_t cur = self->p20;
        uint32_t last = self->p24 + self->p28 * 4u - 4u;
        if (cur < last) {
            uint32_t nxt = cur + 4;
            self->p20 = nxt;
            FIELD(uint32_t, nxt, 0) = block;
            uint32_t slot = self->p20;
            uint32_t val = FIELD(uint32_t, slot, 0);
            self->p14 = val;
            self->p18 = val + 0xff0;
            self->p1c = block;
            self->p20 = slot;
            return slot;
        }
    }

    {
        int32_t count = ((int32_t)(self->p20 - self->p10) >> 2) + 1;
        uint32_t slots2 = (uint32_t)count * 2u;
        int32_t bytes = (int32_t)(slots2 * 4u);
        if (bytes < 0)
            bytes = 0;
        uint32_t newbase = CALL(Mem_Alloc, (uint32_t)bytes);
        uint32_t middle = newbase + ((slots2 >> 2) * 4u);
        uint32_t old_begin = self->p10;
        uint32_t src = old_begin;
        uint32_t stop = self->p20 + 4;
        uint32_t dst = middle;
        if (src != stop) {
            do {
                uint32_t val = FIELD(uint32_t, src, 0);
                src += 4;
                FIELD(uint32_t, dst, 0) = val;
                dst += 4;
            } while (src != stop);
        }
        uint32_t oldbase = self->p24;
        CALL(Mem_Free, oldbase);
        self->p24 = newbase;
        self->p28 = (uint32_t)count * 2u;
        uint32_t newslot = middle + (uint32_t)count * 4u;
        FIELD(uint32_t, newslot, 0) = block;
        uint32_t saved0c = self->p0c;
        uint32_t first = FIELD(uint32_t, middle, 0);
        self->p04 = first;
        self->p08 = first + 0xff0;
        self->p0c = saved0c;
        self->p10 = middle;
        uint32_t newbuf = FIELD(uint32_t, newslot, 0);
        self->p14 = newbuf;
        self->p18 = newbuf + 0xff0;
        self->p1c = block;
        self->p20 = newslot;
        return newslot;
    }
}
