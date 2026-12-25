#include "../decomp.h"

GAME_FN(0x583120, CDECLCALL, uint32_t, CanUse_TornadoBird, (void)) {
    int32_t a = (int32_t)CALL(Field_CountSpells, 1, 0, 0, 1);
    int32_t b = (int32_t)CALL(Field_CountSpells, 0, 0, 0, 1);
    return (uint32_t)((a + b) >= 2);
}
