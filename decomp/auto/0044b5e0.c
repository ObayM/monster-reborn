#include "../types/std.h"

/* Reads four bytes into dst: either from the vector's data (advancing the index at this+0x18),
   or, when the flag at this+0x14 is set, by inserting four single bytes into the sub-vector at this+0x04 */
GAME_FN(0x44b5e0, THISCALL, uint8_t *, Stream_XferU32, (uint8_t *self, uint8_t *dst)) {
    Vector *vec = (Vector *)(self + 4);
    if (FIELD(uint8_t, self, 0x14) != 0) {
        for (int i = 0; i < 4; i++) {
            CALL(Vector_InsertBytes, vec, vec->last, 1, dst + i);
        }
        return self;
    }
    for (int i = 0; i < 4; i++) {
        uint32_t idx = FIELD(uint32_t, self, 0x18);
        FIELD(uint32_t, self, 0x18) = idx + 1;
        dst[i] = vec->first[idx];
    }
    return self;
}
