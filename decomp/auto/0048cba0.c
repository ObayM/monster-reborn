#include "../decomp.h"

/* returns 1 if the byte field at this+0x14 is nonzero, else 0 */
GAME_FN(0x48cba0, THISCALL, uint32_t, sub_48cba0, (void *self)) {
    return (*(uint8_t *)((uint8_t *)self + 0x14) != 0) ? 1u : 0u;
}
