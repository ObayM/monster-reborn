#include "../decomp.h"

GAME_FN(0x569cb0, CDECLCALL, uint32_t, Player_HasToonWorld, (uint32_t player)) {
    return (int32_t)CALL(Field_FindFaceUpSpell, player, 0x3ba) >= 0 ? 1u : 0u;
}
