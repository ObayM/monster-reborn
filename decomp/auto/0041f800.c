#include "../decomp.h"

/* clears a byte flag at offset 0x18 of the object */
GAME_FN(0x41f800, THISCALL, void, ChainMark_Resume, (uint8_t *self)) {
    self[0x18] = 1;
}
