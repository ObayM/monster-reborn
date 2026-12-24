#include "../decomp.h"

/* registers a game callback/table entry by calling a stdcall registration routine */
GAME_FN(0x45c0e0, CDECLCALL, uint32_t, sub_45c0e0, (void)) {
    return CALL_STD(0x5c3e67, 0x5f32a8, 0x10, 2, 0x4597b0, 0x45b9f0);
}
