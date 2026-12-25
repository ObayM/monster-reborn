#include "../types/field_view.h"

/* Packs the player and the zone (in the high byte) into the marked fields at this+0x20 */
GAME_FN(0x4497a0, THISCALL, uint32_t, FieldView_SetMarkedZone, (FieldView *self, uint32_t player, uint32_t zone)) {
    uint32_t packed = ((zone & 0xff) << 8) | (player & 0xff);
    FIELD(uint32_t, self, 0x20) = packed;
    return packed;
}
