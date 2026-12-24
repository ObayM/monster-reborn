#include "../decomp.h"

/* returns the enclosing object pointer located 0x38 bytes before this */
GAME_FN(0x491f60, THISCALL, uint32_t, sub_491f60, (uint32_t self)) {
    return self - 0x38;
}
