#include "../decomp.h"

/* clears four fields of the object (offset 0, then 0x154, 0x150, 0x158) */
GAME_FN(0x46aa60, THISCALL, void, SelectBox_Reset, (char *self)) {
    *(uint32_t *)(self + 0x000) = 0;
    *(uint32_t *)(self + 0x154) = 0;
    *(uint32_t *)(self + 0x150) = 0;
    *(uint32_t *)(self + 0x158) = 0;
}
