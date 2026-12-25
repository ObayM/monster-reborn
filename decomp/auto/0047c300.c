#include "../decomp.h"

/* adjustor thunk: subtracts 0x3c4 from this and tail-jumps to the real method (which takes one stack arg) */
GAME_FN(0x47c300, THISCALL, uint32_t, JapaneseTextBox_DeleteThunk, (uint8_t *self, uint32_t arg)) {
    return CALL(JapaneseTextBox_Delete, self - 0x3c4, arg);
}
