#include "../decomp.h"

/* reads a byte field at offset 0x178 of the object */
GAME_FN(0x54be50, THISCALL, uint8_t, sub_54be50, (uint8_t *self)) {
    return *(uint8_t *)(self + 0x178);
}
