#include "../decomp.h"

/* frees the buffer at +4 and clears pointer and two adjacent fields */
GAME_FN(0x45b9f0, THISCALL, void, Vector_Free, (void *self)) {
    CALL(Mem_Free, FIELD(uint32_t, self, 4));
    FIELD(uint32_t, self, 4) = 0;
    FIELD(uint32_t, self, 8) = 0;
    FIELD(uint32_t, self, 0xc) = 0;
}
