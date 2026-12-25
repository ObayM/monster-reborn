#include "../types/duel.h"

/* Des Gardius is summoned with Grand Tiki Elder or Melchid as one of its two tributes. */
GAME_FN(0x5ab580, CDECLCALL, uint32_t, Summon_CheckDesGardius, (uint32_t player)) {
    if ((int32_t)CALL(Field_CountActiveBoth, KIND_MASK_OF_RESTRICT) > 0)
        return 0;

    if ((int32_t)CALL(Field_CountTributes, player, 0xffffffff) < 2)
        return 0;

    for (uint32_t side = 0; side < 2; side++) {
        uint32_t owner = side ^ player;

        for (uint32_t place = 0; place < 5; place++) {
            if (!CALL(Place_CanTribute, player, owner, place))
                continue;
            uint32_t kind = CALL(Card_Kind, PLACE_OF(owner, place)->card.id) & 0xffff;
            if (kind == KIND_GRAND_TIKI_ELDER || kind == KIND_MELCHID_THE_FOUR_FACE_BEAST)
                return 1;
        }
    }

    return 0;
}
