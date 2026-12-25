#include "../decomp.h"

/* Scans the entries of one of two side-tables; returns 1 if an entry satisfies a set of filter checks */
GAME_FN(0x5b5120, CDECLCALL, uint32_t, sub_5b5120, (uint8_t *param_1)) {
    uint32_t bit = param_1[2] & 1;
    if ((int32_t)CALL(Field_CountTributesForSummon, 1 - bit, 0xffffffffu) <= 0)
        return 0;

    bit = param_1[2] & 1;
    uint32_t off = bit * 0xd44;
    if (GAME_VAR(uint32_t, Player_State + off) & 0x20000)
        return 0;
    uint32_t count = GAME_VAR(uint8_t, Player_HandCount + off);
    if (count == 0)
        return 0;

    uint32_t i = 0;
    for (;;) {
        uint16_t w = GAME_VAR(uint16_t, Player_Hand + off + 4 * i);
        uint32_t id = (uint32_t)w & 0xfff;

        if (CALL(Card_IsMonster, id) != 0) {
            if (CALL(Card_IsSpecialSummonOnly, id) == 0) {
                uint32_t v1 = CALL(Card_Level, id);
                if ((uint16_t)v1 > 4) {
                    uint32_t v2 = CALL(Card_Level, id);
                    if ((uint16_t)v2 < 7)
                        return 1;
                    bit = param_1[2] & 1;
                    if (CALL(Field_CountMonsters, bit) != 0)
                        return 1;
                }
            }
        }

        bit = param_1[2] & 1;
        i++;
        off = bit * 0xd44;
        count = GAME_VAR(uint8_t, Player_HandCount + off);
        if (!((int32_t)i < (int32_t)count))
            break;
    }
    return 0;
}
