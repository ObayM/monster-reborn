#include "../decomp.h"

/* reads 4 bytes into dst: either from the internal buffer at +8 (incrementing the index at +0x18),
   or, when the flag at +0x14 is set, by inserting 4 single bytes into the vector object at this+4 */
GAME_FN(0x44b5e0, THISCALL, uint8_t *, Buffer_Read4_44b5e0, (uint8_t *self, uint8_t *dst)) {
    if (FIELD(uint8_t, self, 0x14) != 0) {
        uint8_t *vec = self + 4;
        int i = 0;
        do {
            uint8_t *pos = FIELD(uint8_t *, vec, 8);
            uint8_t *val = (uint8_t *)((uint32_t)dst + i);
            CALL(Vector_InsertN_45bc20, vec, pos, 1, val);
            i += 1;
        } while (i < 4);
        return self;
    }
    {
        int i = 0;
        do {
            int idx = FIELD(int, self, 0x18);
            i += 1;
            FIELD(int, self, 0x18) = idx + 1;
            uint8_t *buf = FIELD(uint8_t *, self, 8);
            dst[i - 1] = buf[idx];
        } while (i < 4);
    }
    return self;
}
