#include "../decomp.h"

GAME_FN(0x57fc40, CDECLCALL, uint32_t, CanUse_HarpiesFeatherDuster, (const uint8_t *param)) {
    uint32_t player = 1u - (param[2] & 1u);
    int32_t result = (int32_t)CALL(Field_CountSpells, player, 0, 0, 1);
    return result > 0 ? 1u : 0u;
}
