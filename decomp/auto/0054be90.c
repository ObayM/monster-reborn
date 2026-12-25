#include "../decomp.h"

/* returns a byte flag/field at offset 0x194 of the object */
GAME_FN(0x54be90, THISCALL, uint8_t, Movie_IsOpen, (uint8_t *self)) {
    return self[0x194];
}
