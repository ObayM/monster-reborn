#include "../decomp.h"

/* checks whether the selected slot has a high value and the other slot has active entries */
GAME_FN(0x57f9b0, CDECLCALL, uint32_t, Slot_CheckOtherActive, (const uint8_t *param))
{
    uint32_t sel = param[2] & 1u;
    uint16_t value = *(const uint16_t *)((const uint8_t *)Player_LifePoints + sel * 0xd44u);

    if (value <= 0x1f4u) {
        return 0;
    }

    uint32_t count = CALL(Field_CountFreeZones, 1u - sel);
    return (count != 0) ? 1u : 0u;
}
