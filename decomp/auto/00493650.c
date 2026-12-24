#include "../decomp.h"

GAME_FN(0x493650, THISCALL, int32_t, sub_493650, (uint8_t *self)) {
    uint32_t ecx = (uint32_t)self - *(uint32_t *)(self - 4);
    return (int32_t)(ecx - 0x30);
}
