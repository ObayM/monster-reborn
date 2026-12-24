#include "../decomp.h"

GAME_FN(0x47be20, THISCALL, uint32_t, sub_47be20, (uint8_t *self)) {
    return *(uint8_t *)(self + 0xc) == 0;
}
