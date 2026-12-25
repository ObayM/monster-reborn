#include "../decomp.h"

/* Reads two bytes into buf: either copies them from this+0x08 (advancing index at this+0x18),
   or inserts them into the sub-vector at this+0x04 when the flag at this+0x14 is set */
GAME_FN(0x44b580, THISCALL, uint32_t, Stream_ReadTwo, (uint8_t *self, uint8_t *buf)) {
    if (FIELD(uint8_t, self, 0x14) != 0) {
        for (int i = 0; i < 2; i++) {
            CALL(Vector_InsertN_45bc20, self + 4, FIELD(uint32_t, self, 0x0c), 1, buf + i);
        }
    } else {
        for (int i = 0; i < 2; i++) {
            uint32_t idx = FIELD(uint32_t, self, 0x18);
            FIELD(uint32_t, self, 0x18) = idx + 1;
            buf[i] = ((uint8_t *)FIELD(uint32_t, self, 0x08))[idx];
        }
    }
    return (uint32_t)(uintptr_t)self;
}
