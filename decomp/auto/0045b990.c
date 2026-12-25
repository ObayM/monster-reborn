#include "../decomp.h"

/* Appends a flag and pointer pair that now owns the pointer. */
GAME_FN(0x45b990, THISCALL, void, Vector_PushOwned, (uint32_t self, uint32_t flag, uint32_t arg)) {
    uint32_t *owner = STACK_ARGS(uint32_t, 0);
    CALL(Vector_InsertOwned, self, FIELD(uint32_t, self, 8), 1, owner);
    if ((uint8_t)owner[0] != 0) {
        CALL(Mem_Free, owner[1]);
    }
}
