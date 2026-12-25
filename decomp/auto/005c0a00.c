#include "../decomp.h"

/* the duration of an effect in milliseconds, or 0 for a bad handle */
GAME_FN(0x5c0a00, CDECLCALL, uint32_t, Sfx_GetLength, (uint32_t handle)) {
    int32_t idx = (int32_t)CALL(Sfx_GetIndex, handle);
    if (idx < 0) return 0;
    return *(uint32_t *)(Sfx_Lengths + (uint32_t)idx * 4);
}
