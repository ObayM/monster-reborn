#include "../decomp.h"

/* registers a game callback/table entry by calling a stdcall registration routine */
GAME_FN(0x45c0e0, CDECLCALL, uint32_t, Hand_ConstructPositions, (void)) {
    return CALL(Array_ConstructEach, 0x5f32a8, 0x10, 2, AT_Vector_ConstructElement, AT_Vector_Free);
}
