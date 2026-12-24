#include "../decomp.h"

/* adjustor thunk: shifts this by 0x3c4 and tail-calls the real method (which takes one stack arg) */
GAME_FN(0x47c300, THISCALL, uint32_t, sub_47c300, (uint8_t *self, uint32_t arg)) {
    return CALL_THIS(0x47c1b0, self - 0x3c4, arg);
}
