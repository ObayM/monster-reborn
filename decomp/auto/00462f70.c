#include "../decomp.h"

/* returns the slot at index [this+0xd8] and decrements the index, wrapping to 8 after 0; NULL if full */
GAME_FN(0x462f70, THISCALL, uint32_t, UndoRing_StepBack, (uint8_t *self)) {
    uint32_t idx = FIELD(uint32_t, self, 0xd8);
    if (FIELD(uint32_t, self, 0xe0) == idx) {
        return 0;
    }
    FIELD(uint32_t, self, 0xd8) = idx - 1;
    uint32_t result = (uint32_t)self + idx * 0x18;
    if (idx == 0) {
        FIELD(uint32_t, self, 0xd8) = 8;
    }
    return result;
}
