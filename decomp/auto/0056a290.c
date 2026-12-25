#include "../types/duel.h"

GAME_FN(0x56a290, CDECLCALL, int32_t, Field_CountTributes, (uint32_t effect, uint32_t skip_spot)) {
    if ((int32_t)CALL(Field_CountActiveBoth, KIND_MASK_OF_RESTRICT) > 0) {
        return 0;
    }
    int32_t count = 0;
    for (int32_t player = 0; player < 2; player++) {
        for (int32_t place = 0; place < 5; place++) {
            if (PLACE_OF(player, place)->card.id == 0) {
                continue;
            }
            if (TABLE_SPOT(player, place) == skip_spot) {
                continue;
            }
            count += (int32_t)CALL(Place_CanTribute, effect, player, place);
        }
    }
    return count;
}
