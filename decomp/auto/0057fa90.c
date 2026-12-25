#include "../decomp.h"

/* Can be used when there are at least two spells or traps on the table */
GAME_FN(0x57fa90, CDECLCALL, uint32_t, CanUse_TigerDragon, (void)) {
    int32_t player1_spells = (int32_t)CALL(Field_CountSpells, 1, 0, 1, 1);
    int32_t player0_spells = (int32_t)CALL(Field_CountSpells, 0, 0, 1, 1);
    return (int32_t)((uint32_t)player1_spells + (uint32_t)player0_spells) >= 2 ? 1u : 0u;
}
