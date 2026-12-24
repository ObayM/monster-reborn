#include "../decomp.h"

/* clears a byte flag at offset 0x20 of the object */
GAME_FN(0x40fb40, THISCALL, void, sub_40fb40, (uint8_t *self)) {
    self[0x20] = 1;
}
