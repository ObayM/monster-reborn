#include "../decomp.h"

/* Validates a state entry using its slot index and 16-bit identifier */
GAME_FN(0x57f2f0, CDECLCALL, uint32_t, sub_57f2f0, (uint8_t *param_1, uint32_t param_2, int32_t param_3)) {
    uint32_t slot;
    uint32_t id;
    (void)param_2;

    if (param_3 == 0) {
        return 0;
    }

    slot = (uint32_t)param_1[2] & 1;
    if ((GAME_VAR(uint32_t, Player_State + slot * 0xd44) & 0x20000) != 0) {
        return 0;
    }

    if (CALL(Field_CountFreeZones, slot) == 0) {
        return 0;
    }

    slot = (uint32_t)param_1[2] & 1;
    id = (uint32_t)*(uint16_t *)param_1;
    return (CALL(Field_HasRoomForSpell, slot, id) != 0) ? 1u : 0u;
}
