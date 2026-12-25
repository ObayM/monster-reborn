#include "../decomp.h"

/* advances a cursor by 0x14 bytes and rolls over to the next block when exhausted */
GAME_FN(0x412830, THISCALL, uint32_t, Deque_PopFront, (uint8_t *self)) {
    uint32_t cursor = FIELD(uint32_t, self, 0x0c);
    FIELD(uint32_t, self, 0x0c) = cursor + 0x14;
    CALL(SharedRef_PopScene, cursor);

    if (--FIELD(uint32_t, self, 0x2c) != 0 &&
        FIELD(uint32_t, self, 0x0c) != FIELD(uint32_t, self, 0x08)) {
        return FIELD(uint32_t, self, 0x08);
    }

    uint32_t *slot = (uint32_t *)FIELD(uint32_t, self, 0x10);
    FIELD(uint32_t, self, 0x10) = (uint32_t)(slot + 1);
    CALL(Mem_Free, *slot);

    if (FIELD(uint32_t, self, 0x2c) != 0) {
        uint32_t *next_slot = (uint32_t *)FIELD(uint32_t, self, 0x10);
        uint32_t block = *next_slot;
        FIELD(uint32_t, self, 0x04) = block;
        FIELD(uint32_t, self, 0x08) = block + 0xff0;
        FIELD(uint32_t, self, 0x0c) = block;
        FIELD(uint32_t, self, 0x10) = (uint32_t)next_slot;
        return (uint32_t)next_slot;
    }

    FIELD(uint32_t, self, 0x04) = 0;
    FIELD(uint32_t, self, 0x08) = 0;
    FIELD(uint32_t, self, 0x0c) = 0;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0x18) = 0;
    uint32_t node = FIELD(uint32_t, self, 0x24);
    FIELD(uint32_t, self, 0x1c) = 0;
    FIELD(uint32_t, self, 0x20) = 0;
    return CALL(Mem_Free, node);
}
