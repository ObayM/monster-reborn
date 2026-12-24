#include "../decomp.h"

/* clears a byte flag at offset 0x10 of the object */
GAME_FN(0x487780, THISCALL, void, sub_487780, (uint8_t *self)) {
    self[0x10] = 1;
}
