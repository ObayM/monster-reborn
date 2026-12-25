#include "../decomp.h"

/* resets a buffer's end pointer to its start (vector clear-style), returns the old end pointer */
GAME_FN(0x55d890, THISCALL, uint32_t, ByteBuffer_BeginWrite, (uint8_t *self)) {
    uint32_t old_end = FIELD(uint32_t, self, 0x0c);
    FIELD(uint32_t, self, 0x0c) = FIELD(uint32_t, self, 0x08);
    FIELD(uint32_t, self, 0x18) = 0;
    FIELD(uint8_t, self, 0x14) = 1;
    return old_end;
}
