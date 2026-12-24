#include "../decomp.h"

/* reads a byte field at offset 0x195 of the object */
GAME_FN(0x54bea0, THISCALL, uint8_t, Object_GetByte195_54bea0, (uint8_t *self)) {
    return self[0x195];
}
