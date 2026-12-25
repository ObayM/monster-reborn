#include "../decomp.h"

/* frees the back block, and empties and frees the whole list when only one block is left */
GAME_FN(0x55d170, THISCALL, void, Deque_DropBackBlock, (uint8_t *self)) {
    uint32_t slot = FIELD(uint32_t, self, 0x20);
    FIELD(uint32_t, self, 0x20) = slot - 4;
    CALL(Mem_Free, FIELD(uint32_t, (void *)slot, 0));
    if (FIELD(uint32_t, self, 0x2c) == 0) {
        if (FIELD(uint32_t, self, 0x10) == FIELD(uint32_t, self, 0x20)) {
            CALL(Mem_Free, FIELD(uint32_t, (void *)FIELD(uint32_t, self, 0x10), 0));
        }
        FIELD(uint32_t, self, 0x04) = 0;
        FIELD(uint32_t, self, 0x08) = 0;
        FIELD(uint32_t, self, 0x0c) = 0;
        FIELD(uint32_t, self, 0x10) = 0;
        FIELD(uint32_t, self, 0x14) = 0;
        FIELD(uint32_t, self, 0x18) = 0;
        FIELD(uint32_t, self, 0x1c) = 0;
        FIELD(uint32_t, self, 0x20) = 0;
        CALL(Mem_Free, FIELD(uint32_t, self, 0x24));
        return;
    }
    uint32_t block = FIELD(uint32_t, (void *)FIELD(uint32_t, self, 0x20), 0);
    FIELD(uint32_t, self, 0x14) = block;
    FIELD(uint32_t, self, 0x18) = block + 0xff0;
    FIELD(uint32_t, self, 0x1c) = block + 0xff0;
}
