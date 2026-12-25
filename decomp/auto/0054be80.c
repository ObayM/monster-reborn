#include "../decomp.h"

/* returns a pointer 0x18d bytes into the object */
GAME_FN(0x54be80, THISCALL, uint32_t, Movie_GetCenterFlag, (uint32_t self)) {
    return self + 0x18d;
}
