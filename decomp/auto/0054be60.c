#include "../decomp.h"

/* returns a pointer to a field at offset 0x120 within the object */
GAME_FN(0x54be60, THISCALL, uint32_t, Movie_GetDrawPos, (uint32_t *self)) {
    return (uint32_t)((uint8_t *)self + 0x120);
}
