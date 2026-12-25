#include "../decomp.h"

/* checks whether a card (defined by a uint16 id + flag byte at param_1) can be selected/played */
GAME_FN(0x582b60, CDECLCALL, uint32_t, sub_582b60, (uint8_t *param_1, uint32_t param_2, uint32_t param_3)) {
    (void)param_2;
    if ((GAME_VAR(uint8_t, Duel_Phase) & 0xe) == 0xa) {
        uint32_t id = CALL(Card_Kind, (uint32_t)*(uint16_t *)param_1);
        uint32_t r = CALL(Selection_Build, (uint32_t)(param_1[2] & 1), id, 0);
        return r != 0;
    }
    if ((int32_t)CALL(Field_CountActiveBoth, 0x453) > 0) {
        return 0;
    }
    uint32_t target = param_3 ? (uint32_t)*(uint16_t *)param_1 : 0;
    uint32_t r = CALL(Hand_HasEnough, (uint32_t)(param_1[2] & 1), 1, target, 1, 0);
    return r != 0;
}
