#include "../decomp.h"

/* adjustor thunk: subtracts the offset stored at [this-4] and tail-calls Stream_Read_493540 (thiscall, ret 8) */
GAME_FN(0x493530, THISCALL, uint32_t, AdjustorThunk_493530, (uint32_t self, uint32_t arg1, uint32_t arg2)) {
    return CALL(Stream_Read_493540, self - *(uint32_t *)(self - 4), arg1, arg2);
}
