#include "../decomp.h"

/* runs three state checks derived from the object's flag byte and reports whether all succeed */
GAME_FN(0x582f20, CDECLCALL, uint32_t, sub_582f20, (uint32_t param1, uint32_t param2, uint32_t param3)) {
    uint16_t flags;

    (void)param2;
    if (param3 != 0) {
        return 0;
    }

    if (CALL(Selection_Build, (uint32_t)(*((uint8_t *)param1 + 2) & 1), 0x5e8, 0) == 0) {
        return 0;
    }

    flags = *(uint16_t *)((uint8_t *)param1 + 2);
    if (CALL(Field_CountTributes,
                   (uint32_t)(flags & 1),
                   ((uint32_t)((flags >> 1) & 0x1f) << 8) | (flags & 1)) == 0) {
        return 0;
    }

    return CALL(Player_CanSpecialSummon, (uint32_t)(*((uint8_t *)param1 + 2) & 1)) != 0;
}
