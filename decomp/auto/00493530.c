#include "../decomp.h"

/* adjustor thunk: subtracts the offset stored at [this-4] and tail-calls Mp3File_Read (thiscall, ret 8) */
GAME_FN(0x493530, THISCALL, uint32_t, Mp3File_ReadThunk, (uint32_t self, uint32_t arg1, uint32_t arg2)) {
    return CALL(Mp3File_Read, self - *(uint32_t *)(self - 4), arg1, arg2);
}
