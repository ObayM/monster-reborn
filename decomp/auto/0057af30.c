#include "../decomp.h"

GAME_FN(0x57af30, CDECLCALL, uint32_t, Target_DarknessApproaches, (uint16_t *param_1, uint32_t param_2)) {
    uint32_t side = param_2 & 0xff;
    uint32_t idx = (param_2 >> 8) & 0xff;
    uint32_t off = idx * 0x90 + (param_2 & 1) * 0xd44;
    uint32_t id = FIELD(uint16_t, (void *)ADDR(Place_Card), off) & 0xfff;

    if (idx >= 5)
        return 0;
    if (id == 0)
        return 0;

    if ((CALL(Card_Kind, id) & 0xffff) >= 0x780) {
        if ((CALL(Card_Kind, id) & 0xffff) <= 0x783)
            return 0;
    }

    if (CALL(Place_CanBeTargeted, side, idx) == 0)
        return 0;

    if ((CALL(Card_Type, (uint32_t)*param_1) & 0xffff) == 0x16) {
        if (CALL(Monster_IgnoresSpells, side, idx) != 0)
            return 0;
    }

    return ((uint32_t)FIELD(uint8_t, (void *)ADDR(Place_Flags), off) >> 1) & 1;
}
