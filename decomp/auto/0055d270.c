#include "../decomp.h"

/* Advances a block-based cursor by index elements of 0x14 bytes, switching blocks when needed */
typedef struct BlockCursor BlockCursor;
struct BlockCursor {
    uint32_t base;   /* 0x00 */
    uint32_t limit;  /* 0x04 */
    uint32_t pos;    /* 0x08 */
    uint32_t table;  /* 0x0c pointer into an array of block base pointers */
};
_Static_assert(offsetof(BlockCursor, base) == 0x00 &&
               offsetof(BlockCursor, limit) == 0x04 &&
               offsetof(BlockCursor, pos) == 0x08 &&
               offsetof(BlockCursor, table) == 0x0c, "BlockCursor");

GAME_FN(0x55d270, THISCALL, uint32_t, BlockCursor_Seek_55d270, (BlockCursor *self, uint32_t index)) {
    uint32_t newPos = self->pos + index * 0x14u;
    int32_t diff = (int32_t)(newPos - self->base);
    int32_t q = diff / 20;
    uint32_t blockDelta;
    uint32_t prod = 0;

    if (q >= 0) {
        blockDelta = (uint32_t)q / 204u;
        prod = (uint32_t)q * 0xa0a0a0a1u;
    } else {
        uint32_t d = 203u - (uint32_t)q;
        blockDelta = 0u - (d / 204u);
    }

    if (blockDelta == 0) {
        self->pos = newPos;
        return prod;
    }

    uint32_t entryAddr = self->table + blockDelta * 4u;
    self->table = entryAddr;
    uint32_t newBase = *(uint32_t *)(uintptr_t)entryAddr;
    self->base = newBase;
    self->limit = newBase + 0xff0u;

    uint32_t rem = (uint32_t)q - blockDelta * 204u;
    uint32_t pos = self->base + rem * 0x14u;
    self->pos = pos;
    return pos;
}
