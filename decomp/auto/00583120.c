#include "../decomp.h"

/* Needs two spells or traps on the field */
GAME_FN(0x583120, CDECLCALL, uint32_t, CanUse_TornadoBird, (void)) {
    int32_t count = (int32_t)CALL(Field_CountSpells, 1, 0, 0, 1) + (int32_t)CALL(Field_CountSpells, 0, 0, 0, 1);
    return count >= 2;
}
