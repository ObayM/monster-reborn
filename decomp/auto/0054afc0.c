#include "../decomp.h"

/* stores a byte passed on the stack into this+8 */
GAME_FN(0x54afc0, THISCALL, void, SetByte_54afc0, (uint8_t *self, uint32_t value)) {
    self[8] = (uint8_t)value;
}
