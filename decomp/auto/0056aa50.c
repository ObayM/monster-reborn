#include "../decomp.h"

/* face-down spells and traps that may be used, of one kind or all */
GAME_FN(0x56aa50, CDECLCALL, uint32_t, Field_CountSetReady, (uint32_t player, uint32_t kind)) {
    return CALL(Field_CountSetReadyIn, ADDR(Player_LifePoints), player, kind);
}
