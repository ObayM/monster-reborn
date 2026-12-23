#include "../decomp.h"

/* returns byte field at offset 0x0c of the object */
GAME_FN(0x4a8d40, THISCALL, uint8_t, sub_4a8d40, (uint8_t *self)) {
    return self[0xc];
}
