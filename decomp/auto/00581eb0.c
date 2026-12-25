#include "../decomp.h"

/* returns whether the game state has a required slot for the player encoded in the low bit of obj[2] */
GAME_FN(0x581eb0, CDECLCALL, uint32_t, Player_CheckSlot, (const uint8_t *obj)) {
    uint32_t player = 1 - (uint32_t)(obj[2] & 1);
    int32_t r = (int32_t)CALL(Field_CountMonstersIf, player, (int32_t)1, (int32_t)0);
    return r > 0 ? 1u : 0u;
}
