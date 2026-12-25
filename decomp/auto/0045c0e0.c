#include "../decomp.h"

/* registers a game callback/table entry by calling a stdcall registration routine */
GAME_FN(0x45c0e0, CDECLCALL, uint32_t, sub_45c0e0, (void)) {
    return CALL(Array_ForEachStride, 0x5f32a8, 0x10, 2, 0x4597b0, AT_Buffer_Free_45b9f0);
}
