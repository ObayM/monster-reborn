#include "../decomp.h"

/* advances a cursor by 0x14 bytes and rolls over to the next block when exhausted */
GAME_FN(0x412830, THISCALL, uint32_t, Cursor_Advance_412830, (uint8_t *self)) {
    uint32_t old_pos = FIELD(uint32_t, self, 0x0c);
    FIELD(uint32_t, self, 0x0c) = old_pos + 0x14;
    CALL_THIS(0x411a90, old_pos);

    uint32_t rem = FIELD(uint32_t, self, 0x2c) - 1;
    FIELD(uint32_t, self, 0x2c) = rem;

    if (rem != 0 && FIELD(uint32_t, self, 0x0c) != FIELD(uint32_t, self, 0x08)) {
        return FIELD(uint32_t, self, 0x08);
    }

    uint32_t *slot = (uint32_t *)FIELD(uint32_t, self, 0x10);
    FIELD(uint32_t, self, 0x10) = (uint32_t)(slot + 1);
    uint32_t value = *slot;
    CALL_CDECL(0x54a2d0, value);

    if (FIELD(uint32_t, self, 0x2c) != 0) {
        uint32_t *next_slot = (uint32_t *)FIELD(uint32_t, self, 0x10);
        uint32_t first = *next_slot;
        FIELD(uint32_t, self, 0x04) = first;
        FIELD(uint32_t, self, 0x08) = first + 0xff0;
        FIELD(uint32_t, self, 0x0c) = first;
        FIELD(uint32_t, self, 0x10) = (uint32_t)next_slot;
        return (uint32_t)next_slot;
    }

    FIELD(uint32_t, self, 0x04) = 0;
    FIELD(uint32_t, self, 0x08) = 0;
    FIELD(uint32_t, self, 0x0c) = 0;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0x18) = 0;
    uint32_t cleanup = FIELD(uint32_t, self, 0x24);
    FIELD(uint32_t, self, 0x1c) = 0;
    FIELD(uint32_t, self, 0x20) = 0;
    return CALL_CDECL(0x54a2d0, cleanup);
}
