#include "../decomp.h"

/* vtordisp this-adjustment thunk: subtracts the vtordisp value stored just before this and tail-jumps to Mp3File_Close */
GAME_FN(0x493490, THISCALL, uint32_t, Mp3File_CloseThunk, (uint32_t self)) {
    uint32_t adjusted = self - *(uint32_t *)(uintptr_t)(self - 4);
    return CALL(Mp3File_Close, adjusted);
}
