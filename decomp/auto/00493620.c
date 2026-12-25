#include "../decomp.h"

/* adjusts the this pointer past an embedded header and tail-calls the real method */
GAME_FN(0x493620, THISCALL, uint32_t, Thunk_AdjustThis_493620, (uint32_t self)) {
    uint32_t delta = *(uint32_t *)(self - 4);
    return CALL(File_GetRelativePosition, self - delta);
}
