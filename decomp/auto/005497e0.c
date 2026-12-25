#include "../decomp.h"

/* resets container then sets size and initializes sub-arrays, zeroing the byte buffer at +0x10 */
GAME_FN(0x5497e0, THISCALL, void, sub_5497e0, (uint32_t *self, int32_t count)) {
    CALL_THIS(((uint32_t *)*self)[0x48 / 4], self);
    CALL(sub_549780, self);
    self[1] = (uint32_t)count;
    if (count != 0) {
        CALL(sub_549cf0, (uint8_t *)self + 0xc, count);
        CALL(Buffer_Realloc, (uint8_t *)self + 0x18, count);
        CALL(Buffer_Realloc, (uint8_t *)self + 0x24, count);
        CALL_THIS(((uint32_t *)*self)[0x44 / 4], self);
        int32_t i = 0;
        if (0 < count) {
            do {
                i++;
                FIELD(uint8_t, FIELD(uint8_t *, self, 0x10), i - 1) = 0;
            } while (i < count);
        }
    }
}
