#include "../decomp.h"

/* adjustor thunk: shifts `this` by the offset stored just before it, then tail-calls the target method */
GAME_FN(0x493590, THISCALL, uint32_t, AdjustorThunk_493590, (uint32_t self)) {
    uint32_t adjusted = self - *(uint32_t *)(self - 4);
    return CALL(Stream_SyncPosition, adjusted);
}
