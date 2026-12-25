#include "../decomp.h"

/* counts (arg1 != 3) or looks up (arg1 == 3) objects in a per-type vector whose key at +0x50 matches arg2 */
GAME_FN(0x4672f0, THISCALL, uint32_t, DeckTable_CountCopies, (uint8_t *self, int32_t arg1, int32_t arg2)) {
    if (arg1 == 3) {
        uint32_t begin = *(uint32_t *)(self + 0x54);
        int32_t i = 0;
        uint32_t off = 0;
        for (;;) {
            int32_t count;
            if (begin == 0) {
                count = 0;
            } else {
                count = (int32_t)(*(uint32_t *)(self + 0x58) - begin) >> 4;
            }
            if (i >= count) {
                return 0;
            }
            uint32_t obj = *(uint32_t *)(*(uint32_t *)(self + 0x54) + off + 4);
            if (*(uint32_t *)(obj + 0x50) == (uint32_t)arg2) {
                uint32_t obj2 = *(uint32_t *)(*(uint32_t *)(self + 0x54) + ((uint32_t)i << 4) + 4);
                return *(uint32_t *)(obj2 + 0x4c);
            }
            i++;
            off += 0x10;
        }
    } else {
        uint32_t vec_off = (uint32_t)(arg1 + 2) << 4;
        uint32_t elem_off = ((uint32_t)arg1 << 4) + 0x24;
        int32_t i = 0;
        uint32_t off = 0;
        uint32_t counter = 0;
        for (;;) {
            uint32_t begin = *(uint32_t *)(self + vec_off + 4);
            int32_t count;
            if (begin == 0) {
                count = 0;
            } else {
                count = (int32_t)(*(uint32_t *)(self + vec_off + 8) - begin) >> 4;
            }
            if (i >= count) {
                return counter;
            }
            uint32_t base = *(uint32_t *)(self + elem_off);
            uint32_t obj = *(uint32_t *)(base + off + 4);
            if (*(uint32_t *)(obj + 0x50) == (uint32_t)arg2) {
                counter++;
            }
            i++;
            off += 0x10;
        }
    }
}
