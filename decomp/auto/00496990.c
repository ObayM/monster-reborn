#include "../decomp.h"

/* returns a pointer offset 0xad bytes into the object */
GAME_FN(0x496990, THISCALL, uint32_t, GetOffsetPtr_496990, (uint32_t *self)) {
    return (uint32_t)self + 0xad;
}
