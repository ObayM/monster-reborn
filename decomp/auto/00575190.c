#include "../decomp.h"

GAME_FN(0x575190, CDECLCALL, uint32_t, Monster_SwitchPositionBy,
        (uint32_t param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4, uint32_t param_5)) {
    uint32_t v = CALL(Card_Type, param_5);
    if ((uint16_t)v == 0x16) {
        if (CALL(Monster_IgnoresSpells, param_1, param_2) != 0) {
            return 0;
        }
    }
    return CALL(Monster_SwitchPosition, param_1, param_2, param_3, param_4, 0);
}
