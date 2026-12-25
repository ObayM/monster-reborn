#include "../decomp.h"

GAME_FN(0x569cb0, CDECLCALL, uint32_t, Player_HasToonWorld, (uint32_t param_1)) {
    int32_t r = (int32_t)CALL(Field_FindFaceUpSpell, param_1, 0x3ba);
    return r >= 0 ? 1u : 0u;
}
