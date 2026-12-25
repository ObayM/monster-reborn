#include "../decomp.h"

/* checks whether the card selected by id/flags on the given side has an available usable slot */
GAME_FN(0x5830b0, CDECLCALL, uint32_t, CardSel_Check, (uint8_t *p)) {
    uint32_t id = *(uint16_t *)p;
    uint32_t side = 1u - (p[2] & 1u);
    uint32_t v = CALL(Card_Kind, id);
    if (CALL(Selection_Build, side, v, 0) != 0) {
        if ((int32_t)CALL(Field_CountFreeZones, side) > 0) {
            if (CALL(Player_CanSpecialSummon, side) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
