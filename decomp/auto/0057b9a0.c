#include "../decomp.h"

/* validates a selection/unit entry against runtime slot and selection tables */
GAME_FN(0x57b9a0, CDECLCALL, uint32_t, sub_57b9a0, (uint8_t *param_1, uint32_t param_2)) {
    uint32_t low = param_2 & 0xff;
    uint32_t mid = (param_2 >> 8) & 0xff;
    uint32_t sel = low & 1;
    uint32_t offset = mid * 0x90 + sel * 0xd44;
    uint32_t code = FIELD(uint16_t, (void *)Place_Card, offset) & 0xfff;

    if (code == 0)
        return 0;

    if (CALL(Place_CanTribute, (uint32_t)(*(uint8_t *)(param_1 + 2) & 1), low, mid) == 0)
        return 0;

    if (CALL(Field_CountFreeZones, (uint32_t)(*(uint8_t *)(param_1 + 2) & 1)) == 0) {
        if ((uint32_t)(*(uint8_t *)(param_1 + 2) & 1) != low)
            return 0;
        if (CALL(Zone_IsUsable, low, mid) == 0)
            return 0;
    }

    if ((uint32_t)(*(uint8_t *)(param_1 + 2) & 1) != low) {
        if ((FIELD(uint8_t, (void *)Place_Flags, offset) & 2) == 0)
            return 0;
    }

    if ((uint16_t)CALL(Card_Level, code) == 0)
        return 0;

    {
        uint32_t value = CALL(Card_Level, code) & 0xffff;
        uint32_t result = CALL(Selection_Build,
                                     (uint32_t)(*(uint8_t *)(param_1 + 2) & 1),
                                     0x526,
                                     value + 1);
        if ((int32_t)result > 0)
            return 1;
    }

    return 0;
}
