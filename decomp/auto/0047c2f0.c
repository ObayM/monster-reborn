#include "../decomp.h"

/* adjustor thunk: subtracts 0x3c4 from this and tail-jumps to the real method (which takes one stack arg) */
GAME_FN(0x47c2f0, THISCALL, uint32_t, sub_47c2f0, (uint32_t self, uint32_t arg)) {
    return CALL(Destruct_47c070, self - 0x3c4, arg);
}
