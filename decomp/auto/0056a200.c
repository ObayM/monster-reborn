#include "../types/duel.h"

/* the tributes the summon can use; with Mask of Restrict on the table there are none */
GAME_FN(0x56a200, CDECLCALL, int32_t, Field_CountTributesForSummon, (uint32_t player, uint32_t except_spot)) {
    if ((int32_t)CALL(Field_CountActiveBoth, KIND_MASK_OF_RESTRICT) > 0) {
        return 0;
    }
    int32_t tributes = 0;
    for (uint32_t side = 0; side < 2; side++) {
        for (uint32_t place = 0; place < 5; place++) {
            if (PLACE_OF(side, place)->card.id != 0 && TABLE_SPOT(side, place) != except_spot) {
                tributes += (int32_t)CALL(Place_CanTributeForSummon, player, side, place);
            }
        }
    }
    return tributes;
}
