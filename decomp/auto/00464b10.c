#include "../decomp.h"

/* returns true if the field at this+0x80 differs from 0x100 */
GAME_FN(0x464b10, THISCALL, uint32_t, sub_464b10, (uint8_t *self)) {
    return FIELD(uint32_t, self, 0x80) != 0x100;
}
