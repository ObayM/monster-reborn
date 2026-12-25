#include "../decomp.h"

/* returns the enclosing object pointer located 0x2d8 bytes before this */
GAME_FN(0x47be30, THISCALL, uint32_t, JapaneseText_GetWords, (uint32_t self)) {
    return self - 0x2d8;
}
